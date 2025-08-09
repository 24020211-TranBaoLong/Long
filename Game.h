#ifndef GAME_H
#define GAME_H

#include <SDL.h>
#include <SDL_ttf.h>
#include <vector>
#include <map>
#include <string>
#include "Board.h"
#include "TileBag.h"
#include "Dictionary.h"

struct PlacedTile {
    Tile tile;
    int row, col;
};

enum class GameState {
    MAIN_MENU,
    PLAYING_PVP,
    PLAYING_AI,
    GUIDE,
    GAME_OVER,
    EXIT
};

class Game {
public:
    Game();
    ~Game();
    bool init();
    void run();

private:
    // Các hàm điều khiển chính
    void processEvents();
    void update();
    void render();
    void cleanUp();

    // Các hàm cho Menu
    bool initMenu();
    void handleMenuEvents(SDL_Event& e);
    void renderMenu();
    void cleanUpMenu();

    // Các hàm cho Game
    bool initGameAssets();
    void handleGameEvents(SDL_Event& e);
    void renderGame();
    void renderPlayerRack();
    void renderDraggedTile();
    void cleanUpGameAssets();
    void renderHUD();
    void renderGameOver();
    void setGameMessage(const std::string& text);

    // Logic chơi game
    void handleSubmit();
    void recallTiles();
    void nextTurn();
    void endGame();
    bool validateMove(std::vector<std::string>& wordsFound);
    int calculateScore(const std::vector<PlacedTile>& placedTiles, const std::vector<std::string>& words);

    // Biến hệ thống
    bool m_isRunning;
    SDL_Window* m_window;
    SDL_Renderer* m_renderer;
    GameState m_currentState;

    // Con trỏ đối tượng game
    Board* m_board;
    TileBag* m_tileBag;
    Dictionary* m_dictionary;

    // Dữ liệu người chơi và lượt chơi
    int m_currentPlayer;
    int m_player1Score, m_player2Score;
    std::vector<Tile> m_player1Rack;
    std::vector<Tile> m_player2Rack;
    int m_consecutivePasses;
    std::vector<PlacedTile> m_tilesOnBoardThisTurn;
    bool m_isFirstMove;

    // Biến kéo/thả
    bool m_isDragging;
    Tile m_draggedTile;
    int m_draggedTileOriginalIndex;
    int m_dragOffsetX, m_dragOffsetY;

    // Biến hẹn giờ
    Uint32 m_turnStartTime;
    const Uint32 TURN_DURATION = 60000; // 60 giây = 60000 ms

    // Tài nguyên Menu
    TTF_Font* m_font;
    TTF_Font* m_hudFont;
    SDL_Texture* m_menuBackgroundTexture;
    SDL_Color m_textColor;
    SDL_Color m_highlightColor;
    SDL_Texture* m_scoresPopupTexture;
    SDL_Rect m_scoresPopupRect;
    bool m_isShowingScores;
    std::map<std::string, SDL_Texture*> m_menuTextures;
    std::map<std::string, SDL_Rect> m_menuRects;

    // Tài nguyên Game
    std::map<char, SDL_Texture*> m_tileTexturesP1;
    std::map<char, SDL_Texture*> m_tileTexturesP2;
    std::map<char, SDL_Texture*> m_tileTexturesLocked;
    std::map<std::string, SDL_Texture*> m_gameButtonTextures;
    std::map<std::string, SDL_Rect> m_gameButtonRects;

    std::map<std::string, SDL_Rect> m_gameOverRects;

    // Biến thông báo
    std::string m_gameMessageText;
    Uint32 m_gameMessageTimer;
};

#endif
