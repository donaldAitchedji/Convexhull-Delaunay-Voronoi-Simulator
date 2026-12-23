# Developer Documentation

This document explains how Geometry Simulator works internally. For installation and controls, see the README.

## 1. Architecture

| Module | Files | Role |
|---|---|---|
| Entry point | `main.c` | Creates, runs and frees the `Game` |
| Application | `src/graphics/game.c` | SDL initialization, assets, toolbar, events, main loop |
| UI elements | `src/graphics/ButtonNoticePoint.c` | Drawing and hit-testing of buttons and notices |
| Points | `src/graphics/Point.c` | Drawing, lookup, deletion, line segments |
| Playback | `src/graphics/steps.c` | Records and replays algorithm steps |
| Algorithms | `src/geometry/convex_hull/` | Graham scan, Jarvis march |
| Containers | `src/data_structures/list.c` | Generic singly linked list |

`game_run` loops while `is_running` is true: it processes events (`game_events`), draws a frame (`game_draw`), then waits 16 ms.

## 2. Data structures

### Linked list

```c
struct element {
    void *data;
    struct element *next;
};
```

| Function | Effect | Ownership of `data` |
|---|---|---|
| `insert_first` | Push a node at the head | Stores the pointer |
| `insert_first_point` | Push a node at the head | Stores a **copy** of the point |
| `remove_first` | Free the head node | Does not free `data` |
| `free_data_list` (in `Point.c`) | Empty the list | Frees nodes and `data` |
| `parcours` | Apply a callback to each link until it returns 1 | Depends on the callback |

### Game

`Game` is the central structure: it holds the whole state of the application and is passed to almost every `game_*` function.

| Group | Field | Role |
|---|---|---|
| SDL | `window`, `renderer` | The window and its 2D renderer |
| SDL | `event` | Last event read by `SDL_PollEvent` |
| Assets | `background` | Background texture |
| Assets | `text_font`, `text_engine` | Font and engine used to create the UI texts |
| Assets | `text_image` | The moving "Simulator" label, which bounces off the window edges |
| UI | `buttons` | Array of `NUMBER_BUTTONS` (9) toolbar buttons |
| UI | `notices` | Array of `NUMBER_NOTICES` (5) pop-up messages |
| State | `grid` | The points, the selection and the hull |
| State | `selecting_rect` | Selection rectangle, `NULL` unless Left Ctrl is held |
| State | `player` | Step-by-step playback (see section 4) |
| State | `is_running` | Set to `false` to leave the main loop |

Lifecycle:

1. `game_new` allocates the structure with `calloc`, then calls `game_init_sdl`, `game_load_media` and `game_add_tools`.
2. `game_run` loops over `game_events` and `game_draw`.
3. `game_free` releases the lists, texts, textures, renderer and window, quits SDL, and sets the caller's pointer to `NULL`.

### ButtonNoticePoint

One structure represents three kinds of objects.

```c
struct ButtonNoticePoint {
    SDL_FRect rect;        // position and size
    SDL_Color color_rect;  // normal color
    Notice notice;         // used if type == 1
    Point point;           // used if type == 2
    Button button;         // used if type == 0
    int type;
};
```

`rect` serves both for drawing and for hit-testing (`is_mouse_inside`).

| Sub-structure | Field | Role |
|---|---|---|
| `Button` | `text`, `color_text` | Label and its color |
| `Button` | `color_rect_pressed` | Color while pressed |
| `Button` | `is_pressed` | Pressed state |
| `Button` | `menu` | Drop-down menu, or `NULL` |
| `Notice` | `text`, `color_text` | Message and its color |
| `Notice` | `is_called` | Whether the notice is shown |
| `Notice` | `timer` | Remaining frames (`NOTICE_TIME` = 100) |
| `Point` | `color_rect_pressed` | Color when selected |
| `Point` | `is_pressed` | Whether the point is selected |
| `Point` | `angle_horizontal` | Sort key used by Graham scan |

The three sub-structures are not a `union`, so every object carries all of them. This is simple, but uses more memory than needed, especially for the copies made by the algorithms.

#### Menus

```c
struct Menu {
    ButtonNoticePoint *buttons;  // menu entries
    int number_buttons;
    bool is_called;              // whether the menu is open
};
```

A menu is an array of buttons stacked under its parent. `Infos_button` is only used at startup, to describe each button's label and menu entries.

#### Indexes

| Index | Button | Notice |
|---|---|---|
| 0 | ConvexHull | No point selected for deletion |
| 1 | ClearCH | Empty grid |
| 2 | DelauTriang | Deletion blocked while a hull is shown |
| 3 | VoronoiDiag | Default mode activated |
| 4 | ClearGrid | Step by Step mode activated |
| 5 | Delete | |
| 6 | DrawLine | |
| 7 | ClearLine | |
| 8 | Unselect | |

### The grid

`Grid` holds three lists:

- `points`: all the points; this list owns them.
- `selected_points`: pointers to points of `points`. Never free the data through this list.
- `pile_points`: the hull, made of copies. Free it with `clear_pile_points`.

## 3. Algorithms

Both functions take the input list, its size, and an optional `StepPlayer *` (`NULL` disables recording). They return a new list of copies, which the caller must free. With three or more points, the first point is repeated to close the polygon.

The input is the selection if there is one, otherwise all the points.

**Screen coordinates:** the y axis points down. The "lowest" point is therefore the one with the largest y, and a visual left turn has a **negative** cross product.

### Graham scan

1. Take the lowest point as the pivot.
2. Sort the other points by angle around the pivot (`atan2f`, insertion sort).
3. For each point, pop the stack while the turn is not counter-clockwise, then push the point.
4. Close the polygon.

Cost: O(n²) because of the insertion sort. Step recording adds its own cost, since each step copies the current stack.

### Jarvis march

1. Start from the lowest point.
2. Test every other point and keep the one with the smallest angle relative to the previous edge.
3. Push it, and repeat until the start point is reached again.

Cost: O(nh), where h is the number of hull vertices (without step recording).

## 4. Step-by-step playback

The algorithms do not animate anything themselves. They run to completion and record snapshots, which are replayed afterwards.

1. `steps_clear` discards the previous recording.
2. The algorithm calls `steps_record` at each notable moment.
3. `steps_start` begins playback with a given delay.
4. On each frame, `steps_update` advances and `steps_draw` renders.

A `Step` stores a copy of the stack, the tested segment (orange), the best candidate (green) and a message. In Default mode, steps that do not change the stack are skipped.

| Constant | Value | Mode |
|---|---|---|
| `DEFAULT_DELAY_MS` | 300 ms | Default |
| `STEP_DELAY_MS` | 600 ms | Step by Step |

## 5. Adding a hull algorithm

Example for Andrew's monotone chain (menu index 2):

1. Implement it in `convex_hull.c`, with the signature `element* andrew_monotone_chain(element** points, int number_points, StepPlayer *sp)`.
2. Update the declaration in `convex_hull.h` (currently `andrew_monoton_chain`, without the last two parameters).
3. In `convex_hull()` in `game.c`, extend the condition to accept index 2 and call the new function.
4. Build the result with `insert_first_point`, and call `steps_record` where useful.

## 6. Known limitations

- **Collinear points in Graham scan:** points with the same angle around the pivot are not ordered by distance. A farthest point can be popped, giving a wrong hull. Fix: break ties by distance in `tri_par_insertion`.
- **Menus:** `game_add_menus` returns inside its loop, so only the first button can have a menu.
- **Hard-coded indexes:** toolbar actions depend on button positions (`case 4`, `case 5`, and so on). An `enum` would be safer.
- **Unused code:** `list.c` still contains library management functions (`livre`, `Exemplaire`) unrelated to this project.
- **Not implemented:** Andrew's chain, Delaunay triangulation, Voronoi diagram.
