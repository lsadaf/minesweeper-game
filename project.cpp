// Minesweeper (CLI) — cleaned & lightly commented
// NOTE: Functionality is unchanged; only formatting & small comments added.
// DEPENDS ON: clui.h (cursor, colors, keyboard input, screen control)

#include <iostream>
#include "clui.h"
#include <time.h>
using namespace std;

// global cursor position (updated by move/press handlers)
int x_cursor, y_cursor;

// current player index, and max player index seen so far
int person = -1, person_all = -1;

// Simple fixed-size int-array holder used for multiple per-player fields
struct arrayoften {
    int array[10];
} length, width, checkflags, mines, endgamecheck, score;

// Very small leaderboard structure (name pointer refers into names[][] storage)
struct leaderboard {
    char* name;
    int score;
} first, second, third, forth;

// Forward decls
void help();
void start_game();
void endgame(int won_or_lost, char names[10][40]);
void new_game(char field[20][20][10], char mineboard[20][20][10], char names[10][40], char lastnames[10][40]);
void change_name(char names[10][40], char lastnames[10][40]); // string
void load_game(char names[10][40], char lastnames[10][40]);
void menu(char names[10][40], char lastnames[10][40], char mineboard[20][20][10], char field[20][20][10]);
void board_start(char field[20][20][10]);
void print_board(char field[20][20][10], char mineboard[20][20][10]);
void minesplaces(char mineboard[20][20][10]);
void flag(char key, char field[20][20][10]);
void minecount(char mineboard[20][20][10]);
void move_cursor(char key);
void presskey(char mineboard[20][20][10], char field[20][20][10], char names[10][40], char lastnames[10][40]);
void reveal_zeros(int i, int j, char field[20][20][10], char mineboard[20][20][10]);
void scoree(int& won_or_lost, char names[10][40]); // (declared but not used; kept as-is)
void leader_board(char names[10][40]);

int main() {
    // init per-player arrays
    for (int i = 0; i < 10; i++) {
        length.array[i] = 0;
        width.array[i] = 0;
        checkflags.array[i] = 0;
        mines.array[i] = 0;
        endgamecheck.array[i] = 0;
    }
    // init leaderboard scores
    first.score = 0; second.score = 0; third.score = 0; forth.score = 0;

    // game boards: [x][y][player]
    char field[20][20][10], mineboard[20][20][10];

    // player name storage
    char names[10][40];
    char lastnames[10][40];

    init_clui();
    change_name(names, lastnames);
    start_game();
    menu(names, lastnames, mineboard, field);
    return 0;
}

void help() {
    cursor_to_pos(7, 2 * length.array[person] + 22);
    cout << "You can save and end the game by pressing 'o'.";
    cursor_to_pos(8, 2 * length.array[person] + 22);
    cout << "Press 'q' to end the game without saving.";
    delay(500);
    cursor_to_pos(3, 1);
}

void start_game() {
    delay(500);
    change_color_rgb(247, 177, 25);
    cout << "Welcome to MinesWeeper!" << endl;
    delay(700);
    reset_color();
    int cols = get_window_cols();
    change_color_rgb(247, 177, 25);
    int row = get_window_rows();
    cursor_to_pos(4, 2 * length.array[person] + 18);
    cout << "Help:";
    reset_color();
    cursor_to_pos(5, 2 * length.array[person] + 22);
    cout << "Use w,a,s,d for moving cursor.";
    cursor_to_pos(6, 2 * length.array[person] + 22);
    delay(500);
    cout << "Press SPACE button to choose.";
    delay(500);
    cursor_to_pos(3, 1);
}

void endgame(int won_or_lost, char names[10][40]) {
    clear_screen();
    if (won_or_lost == 1) {
        score.array[person] += 1;
        delay(1000);
        change_color_rgb(90, 222, 67);
        cout << "You won!" << endl;
        delay(4000);
        length.array[person] = 0; // helps generate a new field
        reset_color();
        clear_screen();
    } else if (won_or_lost == 0) {
        change_color_rgb(201, 12, 28);
        cout << "You lost!" << endl;
        delay(4000);
        length.array[person] = 0;
        reset_color();
        clear_screen();
    } else {
        cout << "GoodBye!" << endl;
        delay(3000);
        clear_screen();
    }
    won_or_lost = -1;
}

void new_game(char field[20][20][10], char mineboard[20][20][10], char names[10][40], char lastnames[10][40]) {
    endgamecheck.array[person] = 0;
    clear_screen();
    int level;
    change_color_rgb(247, 177, 25);
    cout << "Choose difficulty level:" << endl;
    reset_color();
    cout << "Press 1 for Beginner     (5 * 5  cells and 6 mines)" << endl;
    cout << "Press 2 for Intermediate (12 * 12 cells and 28 mines)" << endl;
    cout << "Press 3 for Advanced     (20 * 20 cells and 96 mines)" << endl;
    cout << "Press 4 to choose the field Manually" << endl;

    // difficulty selection (non-blocking read)
    while (true) {
        int level = nb_getch();
        if (level == '1') {
            width.array[person] = 5;
            length.array[person] = 5;
            mines.array[person] = 6;
            break;
        }
        if (level == '2') {
            width.array[person] = 12;
            length.array[person] = 12;
            mines.array[person] = 28;
            break;
        }
        if (level == '3') {
            width.array[person] = 20;
            length.array[person] = 20;
            mines.array[person] = 96;
            break;
        }
        if (level == '4') {
            clear_screen();
            // manual width
            while (true) {
                cout << "Choose field's width (Between 5 and 20): ";
                cout << "    ";
                cursor_backward(4);
                cin >> width.array[person];
                if (width.array[person] <= 20 && width.array[person] >= 5) {
                    break;
                }
                change_color_rgb(201, 12, 28);
                cout << "Undefined number!! Try Again" << endl;
                reset_color();
                delay(1000);
                corsur_up(1);
                cout << "                              " << endl;
                corsur_up(2);
                delay(20);
            }
            // manual length
            while (true) {
                cout << "Choose field's length (Between 5 and 20): ";
                cout << "    ";
                cursor_backward(4);
                cin >> length.array[person];
                if (length.array[person] <= 20 && length.array[person] >= 5) {
                    break;
                }
                change_color_rgb(201, 12, 28);
                cout << "Undefined number!! Try Again" << endl;
                reset_color();
                delay(1000);
                corsur_up(1);
                cout << "                              " << endl;
                corsur_up(2);
                delay(20);
            }
            // manual mines
            while (true) {
                cout << "Choose number of mines (it must be less than " << width.array[person] * length.array[person] << "): ";
                cout << "    ";
                cursor_backward(4);
                cin >> mines.array[person];
                if (mines.array[person] < width.array[person] * length.array[person]) {
                    break;
                }
                change_color_rgb(201, 12, 28);
                cout << "Undefined number!! Try Again" << endl;
                reset_color();
                delay(1000);
                corsur_up(1);
                cout << "                              " << endl;
                corsur_up(2);
                delay(20);
            }
            break;
        }
    }

    clear_screen();
    int cols = get_window_cols();
    int row = get_window_rows();
    start_game();

    // draw top/bottom border line
    change_color_rgb(247, 177, 25);
    for (int i = 1; i <= cols; i++) {
        cursor_to_pos(2, i);
        cout << "-";
        delay(10);
        if (row > length.array[person] + 3) {
            cursor_to_pos(width.array[person] + 4, i);
            cout << "-";
        }
    }
    reset_color();

    cursor_to_pos(3, 1);
    board_start(field);
    help();
    print_board(field, mineboard);
    minesplaces(mineboard);
    minecount(mineboard);
    presskey(mineboard, field, names, lastnames);
}

void change_name(char names[10][40], char lastnames[10][40]) {
    clear_screen();
    person_all++;
    person = person_all;
    cout << "Please enter your Firstname and Lastname: ";
    cin >> names[person] >> lastnames[person];
}

void load_game(char names[10][40], char lastnames[10][40]) {
    clear_screen();
    change_color_rgb(247, 177, 25);
    cout << "Play as:" << endl;
    reset_color();

    while (true) {
        int j = 0;
        for (int i = 0; i <= person_all; i++) {
            cout << i + 1 << ". ";
            j = 0;
            while (names[i][j] != '\0') { cout << names[i][j]; j++; }
            cout << " ";
            j = 0;
            while (lastnames[i][j] != '\0') { cout << lastnames[i][j]; j++; }
            cout << endl;
            delay(70);
        }
        break;
    }

    cursor_to_pos(2, 1);
    while (true) {
        int key = nb_getch();
        if (key == 'w') {
            int check_cursor_position = get_cursor_x();
            if (check_cursor_position < 3) {
                continue;
            }
            corsur_up(1);
        } else if (key == 's') {
            int check_cursor_position = get_cursor_x();
            if (check_cursor_position > person_all + 1) {
                continue;
            }
            cursor_down(1);
        } else if (key == 32) { // space
            person = get_cursor_x() - 2;
            return;
        }
    }
}

void menu(char names[10][40], char lastnames[10][40], char mineboard[20][20][10], char field[20][20][10]) {
    cursor_to_pos(3, 1);
    change_color_rgb(247, 177, 25);
    cout << "Menu:" << endl;
    delay(1000);
    reset_color();
    cout << ">>New Game" << endl;       // position (4,1)
    delay(270);
    cout << ">>Load Game" << endl;      // position (5,1)
    delay(270);
    cout << ">>Change Name" << endl;    // position (6,1)
    delay(270);
    cout << ">>Leaderboard" << endl;    // position (7,1)
    delay(270);
    cout << ">>Quit";
    cursor_to_pos(4, 1);

    while (true) {
        int key = nb_getch();
        if (key == 'w') {
            int check_cursor_position = get_cursor_x();
            if (check_cursor_position < 5) {
                continue;
            }
            corsur_up(1);
        } else if (key == 's') {
            int check_cursor_position = get_cursor_x();
            if (check_cursor_position > 7) {
                continue;
            }
            cursor_down(1);
        } else if (key == 32) { // SPACE
            int y_pos = get_cursor_x() - 3;
            if (y_pos == 1) {
                clear_screen();
                new_game(field, mineboard, names, lastnames);
            } else if (y_pos == 2) {
                load_game(names, lastnames);
                if (length.array[person] == 0) { // if name saved earlier but never played
                    new_game(field, mineboard, names, lastnames);
                } else {
                    clear_screen();
                    for (int i = 0; i < length.array[person]; i++) {
                        for (int j = 0; j < width.array[person]; j++) {
                            if (field[i][j][person] == '#') {
                                new_game(field, mineboard, names, lastnames);
                                break;
                            }
                        }
                    }
                    print_board(field, mineboard);
                    presskey(mineboard, field, names, lastnames);
                }
            } else if (y_pos == 3) {
                change_name(names, lastnames);
                menu(names, lastnames, mineboard, field);
                break;
            } else if (y_pos == 4) {
                leader_board(names);
                while (true) {
                    int keyy = nb_getch();
                    if (keyy == 'z') { // when z is pressed
                        clear_screen();
                        quit();
                    }
                }
                menu(names, lastnames, mineboard, field);
            } else if (y_pos == 5) {
                quit();
            }
        }
    }
    menu(names, lastnames, mineboard, field);
}

void board_start(char field[20][20][10]) {
    for (int i = 0; i < length.array[person]; i++) {
        for (int j = 0; j < width.array[person]; j++) {
            field[i][j][person] = 'X';
        }
    }
    return;
}

void print_board(char field[20][20][10], char mineboard[20][20][10]) {
    start_game();
    help();
    cursor_to_pos(3, 1);
    cout << "Generating the field..." << endl;
    delay(700);

    // Render grid with spacing and per-digit color
    for (int i = 0; i < width.array[person]; i++) {
        for (int j = 0; j < length.array[person]; j++) {
            char a = field[j][i][person];
            if (a == '0') {
                change_color_rgb(9, 140, 7); cout << a; reset_color();
            } else if (a == '1') {
                change_color_rgb(34, 185, 212); cout << a; reset_color();
            } else if (a == '2') {
                change_color_rgb(8, 75, 191); cout << field[j][i][person]; reset_color();
            } else if (a == '3') {
                change_color_rgb(217, 103, 15); cout << a; reset_color();
            } else if (a == '4') {
                change_color_rgb(167, 96, 230); cout << a; reset_color();
            } else if (a == '5') {
                change_color_rgb(230, 127, 96); cout << a; reset_color();
            } else if (a == '6') {
                change_color_rgb(181, 42, 0); cout << a; reset_color();
            } else {
                cout << a;
            }
            if (j < length.array[person] - 1) {
                cout << " ";
                continue;
            }
            delay(20);
        }
        if (i < width.array[person] - 1) cout << endl;
    }
    delay(20);
    cursor_to_pos(3, 1);
    delay(200);
    cout << "                          " << endl;
    return;
}

void minesplaces(char mineboard[20][20][10]) {
    srand(time(0)); // seeding here (kept as original behavior)
    // init all to '0'
    for (int i = 0; i < length.array[person]; i++) {
        for (int j = 0; j < width.array[person]; j++) {
            mineboard[i][j][person] = '0';
        }
    }
    // place # mines randomly (avoid duplicates)
    for (int i = 0; i < mines.array[person];) {
        int random = rand() % (length.array[person] * width.array[person]);
        int row = random / width.array[person];
        int col = random % length.array[person];
        if (mineboard[row][col][person] == '#') {
            continue; // when a position repeats
        }
        mineboard[row][col][person] = '#';
        i++;
    }
}

void flag(char key, char field[20][20][10]) {
    y_cursor = get_cursor_x() - 4;
    x_cursor = (get_cursor_y() - 1) / 2;

    if (key == 'f' && field[x_cursor][y_cursor][person] == 'X') {
        if (checkflags.array[person] >= mines.array[person]) {
            save_cursor();
            cursor_to_pos(3, 1);
            change_color_rgb(201, 12, 28);
            cout << "Error: You used all your flags!!";
            delay(3500);
            cursor_to_pos(3, 1);
            cout << "                                ";
            restore_cursor();
            reset_color();
            return;
        } else if (key == 'f' && field[x_cursor][y_cursor][person] == 'F') { // (unreachable as written; left intact)
            field[x_cursor][y_cursor][person] = 'X';
            cout << "X";
            cursor_backward(1);
        }
        field[x_cursor][y_cursor][person] = 'F';
        cout << "F";
        cursor_backward(1);
        checkflags.array[person] += 1;
    }
    return;
}

void minecount(char mineboard[20][20][10]) {
    for (int col = 0; col < length.array[person]; col++) {
        for (int row = 0; row < width.array[person]; row++) {
            if (mineboard[row][col][person] == '#') {
                for (int x = row - 1; x <= row + 1; x++) {
                    for (int y = col - 1; y <= col + 1; y++) {
                        if (x >= 0 && x < width.array[person]) {
                            if (y >= 0 && y < length.array[person]) {
                                if (mineboard[x][y][person] != '#') {
                                    mineboard[x][y][person] += 1;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

void move_cursor(char key) { // w,a,s,d
    if (key == 'w') {
        int check_cursor_position = get_cursor_x();
        if (check_cursor_position < 5) {
            return;
        }
        corsur_up(1);
    } else if (key == 's') {
        int check_cursor_position = get_cursor_x();
        if (check_cursor_position > 2 + width.array[person]) {
            return;
        }
        cursor_down(1);
        return;
    } else if (key == 'd') {
        int check_cursor_position = get_cursor_y();
        if (check_cursor_position > 2 * length.array[person] - 2) {
            return;
        }
        cursor_forward(2);
        return;
    } else if (key == 'a') {
        cursor_backward(2);
        return;
    }
}

void presskey(char mineboard[20][20][10], char field[20][20][10], char names[10][40], char lastnames[10][40]) {
    while (true) {
        // win check: number of revealed cells equals total non-mine cells
        if (endgamecheck.array[person] == (length.array[person] * width.array[person]) - mines.array[person]) {
            delay(1000);
            endgame(1, names);
            break;
        }

        int key = nb_getch();
        move_cursor(key);
        flag(key, field);

        if (key == 'o') { // save & end (UI only; no serialization here)
            delay(200);
            endgame(2, names);
            menu(names, lastnames, mineboard, field);
            break;
        }
        if (key == 'q') { // end without saving
            delay(200);
            endgame(2, names);
            menu(names, lastnames, mineboard, field);
            break;
        }

        if (key == 32) { // SPACE to reveal
            if (field[x_cursor][y_cursor][person] == 'X') {
                y_cursor = get_cursor_x() - 4;
                x_cursor = (get_cursor_y() - 1) / 2;

                if (mineboard[x_cursor][y_cursor][person] == '#') { // hit a mine
                    change_color_rgb(201, 12, 28);
                    field[x_cursor][y_cursor][person] = mineboard[x_cursor][y_cursor][person];
                    cout << field[x_cursor][y_cursor][person];
                    cursor_forward(1);
                    reset_color();
                    delay(1500);
                    endgame(0, names);
                    break;
                } else {
                    endgamecheck.array[person] += 1;
                    if (mineboard[x_cursor][y_cursor][person] == '0') {
                        endgamecheck.array[person] -= 1;
                        reveal_zeros(x_cursor, y_cursor, field, mineboard);
                    } else if (mineboard[x_cursor][y_cursor][person] == '1') {
                        change_color_rgb(34, 185, 212);
                        field[x_cursor][y_cursor][person] = mineboard[x_cursor][y_cursor][person];
                        cout << field[x_cursor][y_cursor][person];
                        reset_color();
                    } else if (mineboard[x_cursor][y_cursor][person] == '2') {
                        change_color_rgb(8, 75, 191);
                        field[x_cursor][y_cursor][person] = mineboard[x_cursor][y_cursor][person];
                        cout << field[x_cursor][y_cursor][person];
                        reset_color();
                    } else if (mineboard[x_cursor][y_cursor][person] == '3') {
                        change_color_rgb(217, 103, 15);
                        field[x_cursor][y_cursor][person] = mineboard[x_cursor][y_cursor][person];
                        cout << field[x_cursor][y_cursor][person];
                        reset_color();
                    } else if (mineboard[x_cursor][y_cursor][person] == '4') {
                        change_color_rgb(167, 96, 230);
                        field[x_cursor][y_cursor][person] = mineboard[x_cursor][y_cursor][person];
                        cout << field[x_cursor][y_cursor][person];
                        reset_color();
                    } else if (mineboard[x_cursor][y_cursor][person] == '5') {
                        change_color_rgb(230, 127, 96);
                        field[x_cursor][y_cursor][person] = mineboard[x_cursor][y_cursor][person];
                        cout << field[x_cursor][y_cursor][person];
                        reset_color();
                    } else if (mineboard[x_cursor][y_cursor][person] == '6') {
                        change_color_rgb(181, 42, 0);
                        field[x_cursor][y_cursor][person] = mineboard[x_cursor][y_cursor][person];
                        cout << field[x_cursor][y_cursor][person];
                        reset_color();
                    } else if (mineboard[x_cursor][y_cursor][person] == '7') {
                        change_color_rgb(181, 42, 0);
                        field[x_cursor][y_cursor][person] = mineboard[x_cursor][y_cursor][person];
                        cout << field[x_cursor][y_cursor][person];
                        reset_color();
                    } else if (mineboard[x_cursor][y_cursor][person] == '8') {
                        change_color_rgb(181, 42, 0);
                        field[x_cursor][y_cursor][person] = mineboard[x_cursor][y_cursor][person];
                        cout << field[x_cursor][y_cursor][person];
                        reset_color();
                    }
                    cursor_backward(1);
                }
            }
        }
    }
    menu(names, lastnames, mineboard, field);
}

void reveal_zeros(int i, int j, char field[20][20][10], char mineboard[20][20][10]) {
    if (field[i][j][person] == 'X' && mineboard[i][j][person] != '#' && i >= 0 && i < length.array[person] && j >= 0 && j < width.array[person]) {
        endgamecheck.array[person] += 1;
        field[i][j][person] = mineboard[i][j][person];

        int y_cursor_r = j + 4;
        int x_cursor_r = 2 * i + 1;
        cursor_to_pos(y_cursor_r, x_cursor_r);

        if (mineboard[i][j][person] == '0') {
            change_color_rgb(9, 140, 7);  field[i][j][person] = mineboard[i][j][person]; cout << field[i][j][person]; reset_color();
        } else if (mineboard[i][j][person] == '1') {
            change_color_rgb(34, 185, 212); field[i][j][person] = mineboard[i][j][person]; cout << field[i][j][person]; reset_color();
        } else if (mineboard[i][j][person] == '2') {
            change_color_rgb(8, 75, 191);   field[i][j][person] = mineboard[i][j][person]; cout << field[i][j][person]; reset_color();
        } else if (mineboard[i][j][person] == '3') {
            change_color_rgb(217, 103, 15); field[i][j][person] = mineboard[i][j][person]; cout << field[i][j][person]; reset_color();
        } else if (mineboard[i][j][person] == '4') {
            change_color_rgb(167, 96, 230); field[i][j][person] = mineboard[i][j][person]; cout << field[i][j][person]; reset_color();
        } else if (mineboard[i][j][person] == '5') {
            change_color_rgb(230, 127, 96); field[i][j][person] = mineboard[i][j][person]; cout << field[i][j][person]; reset_color();
        } else if (mineboard[i][j][person] == '6') {
            change_color_rgb(181, 42, 0);   field[i][j][person] = mineboard[i][j][person]; cout << field[i][j][person]; reset_color();
        } else if (mineboard[i][j][person] == '7') {
            change_color_rgb(181, 42, 0);   field[i][j][person] = mineboard[i][j][person]; cout << field[i][j][person]; reset_color();
        } else if (mineboard[i][j][person] == '8') {
            change_color_rgb(181, 42, 0);   field[i][j][person] = mineboard[i][j][person]; cout << field[i][j][person]; reset_color();
        }

        if (mineboard[i][j][person] == '0') {
            // recursively reveal 8 neighbors (kept recursive as original)
            reveal_zeros(i, j - 1, field, mineboard);
            reveal_zeros(i, j + 1, field, mineboard);
            reveal_zeros(i - 1, j - 1, field, mineboard);
            reveal_zeros(i + 1, j - 1, field, mineboard);
            reveal_zeros(i + 1, j + 1, field, mineboard);
            reveal_zeros(i - 1, j + 1, field, mineboard);
            reveal_zeros(i - 1, j, field, mineboard);
            reveal_zeros(i + 1, j, field, mineboard);
        }
    }
}

void leader_board(char names[10][40]) {
    for (int i = 0; i <= person_all; i++) {
        if (score.array[i] >= first.score && score.array[i] >= second.score && score.array[i] >= third.score && score.array[i] >= forth.score) {
            forth.score = third.score; forth.name = third.name;
            third.score = second.score; third.name = second.name;
            second.score = first.score; second.name = first.name;
            first.score = score.array[i]; first.name = names[i];
        } else if (score.array[i] >= second.score && score.array[i] >= third.score && score.array[i] >= forth.score) {
            forth.score = third.score; forth.name = third.name;
            third.score = second.score; third.name = second.name;
            second.score = score.array[i]; second.name = names[i];
        } else if (score.array[i] >= third.score && score.array[i] >= forth.score) {
            forth.score = third.score; forth.name = third.name;
            third.score = score.array[i]; third.name = names[i];
        } else if (score.array[i] >= forth.score) {
            forth.score = score.array[i]; forth.name = names[i];
        }
    }

    clear_screen();
    change_color_rgb(247, 177, 25);
    cout << "(Press z to end the game)" << endl;
    cout << "Leaderboard:" << endl;
    reset_color();
    cout << "1. " << first.name  << " " << first.score  << endl;
    cout << "2. " << second.name << " " << second.score << endl;
    cout << "3. " << third.name  << " " << third.score  << endl;
    cout << "4. " << forth.name  << " " << forth.score  << endl;
    cursor_to_pos(1, 1);
}
