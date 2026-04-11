#include <iostream>
#include <array>
#include <raylib.h>

constexpr int g_width { 500 };
constexpr int g_height { 500 };
constexpr int g_grid_size { g_width / 10 };

struct Object { 
    int Start {};
    int End {};
};

constexpr std::array<Object, 6> g_ladders {{ { 74, 92 }, { 62, 81 }, { 50, 69 }, { 42, 63 }, { 13, 46 }, { 4, 25 } }};
constexpr std::array<Object, 8> g_snakes {{ { 99, 41 }, { 95, 77 }, { 89, 53 }, { 66, 45 }, { 54, 31 }, { 43, 18 }, { 40, 3 }, { 27, 5 }, }};
constexpr Color colors[] { RED, GREEN, BLUE, YELLOW };

int get_cell_number(const Vector2 &grid_point) 
{ 
    return 100 - (static_cast<int>(grid_point.y) * 10 + static_cast<int>(grid_point.x));
}

Vector2 get_grid_point(int cell_number) 
{ 
    int index { 100 - cell_number };
    int x { index % 10 };
    int y { index / 10 };

    return Vector2{ float(x), float(y) };
}

struct Piece { 
    int id {};
    int steps {-1};
    bool has_finished { false };

    void move(int dice_roll, Piece *pieces) 
    { 
        if (steps == -1 && dice_roll == 6) { 
            steps = 1;
            return;
        }

        else if (steps == -1 && dice_roll != 6) { 
            return;
        }

        if (steps == 100) 
            has_finished = true;

        if ((steps + dice_roll) <= 100) { 
            steps += dice_roll;
            for (const auto& ladder : g_ladders) { 
                if (steps == ladder.Start) { 
                    steps = ladder.End;
                    break;
                }
            }

            for (const auto& snake : g_snakes) { 
                if (steps == snake.Start) { 
                    steps = snake.End;
                    break;
                }
            }
        }

        for (int i = 0; i < 4; ++i) { 
            if (pieces[i].id == id) continue; // don't kick yourself out :D
            if (pieces[i].has_finished) continue;

            if (pieces[i].steps == steps)
                pieces[i].steps = -1;
        }
    }
};

void draw_piece(const Piece& pnt) 
{ 
    if (pnt.steps == -1) return;
    Vector2 location { get_grid_point(pnt.steps) };

    Vector2 head { (location.x * g_grid_size) + g_grid_size / 2, (location.y * g_grid_size) + g_grid_size * 0.25f };
    DrawCircle(head.x, head.y, 5.0f, colors[pnt.id]);
    Vector2 leg_left { head.x - g_grid_size * 0.25f, head.y + (g_grid_size * 0.45f) }; 
    Vector2 leg_right { head.x + g_grid_size * 0.25f, head.y + (g_grid_size * 0.45f) }; 
    DrawTriangle(head, leg_left, leg_right, colors[pnt.id]);

    DrawTriangleLines(head, leg_left, leg_right, BLACK);
    DrawCircleLines(head.x, head.y, 5.0f, BLACK);
}

void draw_lines() { 
    for (const auto& ladder : g_ladders) { 
        Vector2 start { get_grid_point(ladder.Start) };
        Vector2 end { get_grid_point(ladder.End) };

        start.x = (start.x * g_grid_size) + g_grid_size / 2;
        start.y = (start.y * g_grid_size) + g_grid_size / 2;

        end.x = (end.x * g_grid_size) + g_grid_size / 2;
        end.y = (end.y * g_grid_size) + g_grid_size / 2;

        DrawLineEx(start, end, 19.0f, BLUE);
    }

    for (const auto& snake : g_snakes) { 
        Vector2 start { get_grid_point(snake.Start) };
        Vector2 end { get_grid_point(snake.End) };

        start.x = (start.x * g_grid_size) + g_grid_size / 2;
        start.y = (start.y * g_grid_size) + g_grid_size / 2;

        end.x = (end.x * g_grid_size) + g_grid_size / 2;
        end.y = (end.y * g_grid_size) + g_grid_size / 2;

        DrawCircleV(start, 8.0f, Fade(RED, 0.5));
        DrawLineEx(start, end, 5.0f, RED);
    }
}

void draw_grid() 
{ 
    for (int i = 0; i < 10; ++i) { 
        int y { i * g_grid_size };
        DrawLine(0, y, g_width * g_grid_size, y, BLACK);
    }

    for (int i = 0; i < 10; ++i) { 
        int x { i * g_grid_size };
        DrawLine(x, 0, x, g_height * g_grid_size, BLACK);
    }

    for (int i = 0; i < 100; ++i) { 
        int x { i % 10 };
        int y { i / 10 };
        int font_size { 20 };

        const char* text { TextFormat("%d", 100 - i) };
        int text_width { MeasureText(text, font_size) };

        int text_x { (x * g_grid_size) + g_grid_size / 2 - text_width / 2 };
        int text_y { (y * g_grid_size) + g_grid_size / 2 - font_size / 2 };

        DrawText(text, text_x, text_y, font_size, BLACK);
    }
}

void draw_dice(Vector2 pos, int value, float size, Color dice_color) { 
    if (value == 0) return;

    DrawRectangleRounded(Rectangle{pos.x + 4, pos.y + 4, size, size}, 0.25f, 4.0f, Fade(BLACK, 0.5f));
    DrawRectangleRounded(Rectangle{pos.x, pos.y, size, size}, 0.25f, 4.0f, dice_color);
    float mid { size * 0.5f };
    float low { size * 0.25f };
    float high { size * 0.75f };
    float radius { size * 0.08f };

    auto dot = [&](float dx, float dy) { 
        DrawCircle(pos.x + dx, pos.y + dy, radius, BLACK);
    };

    if (value % 2) dot(mid, mid);

    if (value > 1) {
        dot(high, low);
        dot(low, high);
    }

    if (value > 3) { 
        dot(low, low);
        dot(high, high);
    }

    if (value == 6) { 
        dot(low, mid);
        dot(high, mid);
    }
}

class Game { 
    private:
        Piece m_player[4];
        int m_dice_value {};
        int m_current_turn {};
        int m_player_count {};
    public:
        bool has_done() { 
            int x {};
            for (int i = 0; i < 4; ++i) { 
                if (m_player[i].has_finished) ++x;
            }

            return (x == 4);
        }
        const int get_dice_value() const { return m_dice_value; }
        const int get_current_turn() const { return m_current_turn; }
        void draw_players() 
        { 
            for (int i = 0; i < 4; ++i)
                draw_piece(m_player[i]);
        }

        Game(int player_count) : m_player_count { player_count }
        { 
            for (int i = 0; i < 4; ++i) { 
                m_player[i].id = i;
                m_player[i].steps = -1;
                if (i >= m_player_count) m_player[i].has_finished = true;
            }
        }

        void roll_dice() 
        { 
            if (IsKeyPressed(KEY_SPACE)) {
                m_dice_value = GetRandomValue(1, 6);
                m_player[m_current_turn].move(m_dice_value, m_player);

                if (m_dice_value != 6) { 
                    advanceTurn();
                }
            }
        }

        void advanceTurn() 
        { 
            int safety_fall { 4 };
            do { 
                m_current_turn = (m_current_turn + 1) % 4; 
                --safety_fall;
            } while(m_player[m_current_turn].has_finished && safety_fall > 0);
        }
};

int main() 
{ 
    InitWindow(g_width, g_height, "Snake and ladders");
    Game game(4);
    while (!WindowShouldClose()) { 
        BeginDrawing(); {
            ClearBackground(WHITE);
            draw_lines();
            game.roll_dice();
            game.draw_players();
            draw_grid();
            draw_dice({g_width / 2 - g_grid_size / 2, g_height / 2 - g_grid_size / 2}, game.get_dice_value(), 0.75f * g_grid_size, colors[game.get_current_turn()]);
            DrawText(TextFormat("%d's turn", game.get_current_turn() + 1), 0, 0, 15.0f, BLACK);
            if (game.has_done()) return 0;
        } EndDrawing();
    }
    return 0;
}
