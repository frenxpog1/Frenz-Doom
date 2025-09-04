#ifndef GAME_H
#define GAME_H

#include <windows.h>

// Function declarations
BOOL init_game(void);
void cleanup_game(void);
void game_loop(void);
void update_game(void);
void render_game(void);
void reset_game(void);

#endif // GAME_H