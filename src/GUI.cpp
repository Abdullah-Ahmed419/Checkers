#include "../include/GUI.h"
#include <iomanip>
#include <sstream>

GUI::GUI(Game &gameRef)
    : window(sf::VideoMode(1100, 650), "Checkers"), game(gameRef)
{
    font.loadFromFile("C:/Windows/Fonts/arial.ttf");
}

int GUI::countPieces(const string &color)
{
    int count = 0;
    Board &board = game.getBoard();
    for (int r = 1; r <= 8; r++)
    {
        for (int c = 1; c <= 8; c++)
        {
            if (board.getPiece({r, c}).getColor() == color)
                count++;
        }
    }
    return count;
}

string GUI::formatTime(float seconds)
{
    int total = (int)seconds;
    if (total < 0)
        total = 0;
    int mins = total / 60;
    int secs = total % 60;

    ostringstream ss;
    ss << setw(2) << setfill('0') << mins << " : "
       << setw(2) << setfill('0') << secs;
    return ss.str();
}

void GUI::drawBackground()
{
    // Outer decorative frame
    sf::RectangleShape frame(sf::Vector2f(1060, 610));
    frame.setPosition(20, 20);
    frame.setFillColor(sf::Color(38, 23, 29));
    frame.setOutlineThickness(2);
    frame.setOutlineColor(sf::Color(190, 150, 100));
    window.draw(frame);
}

void GUI::drawTurnBanner()
{
    // Pill box above the board
    sf::RectangleShape banner(sf::Vector2f(240, 44));
    banner.setPosition(BOARD_X + 120, 34);
    banner.setFillColor(sf::Color(55, 30, 36));
    banner.setOutlineThickness(2);
    banner.setOutlineColor(sf::Color(190, 150, 100));
    window.draw(banner);

    string statusText;
    sf::Color dotColor;
        if (game.isGameOver())
        {
            string w = (game.getWinner() == "Black") ? "White" : "Red";
            statusText = w + " Wins!";
            dotColor = (game.getWinner() == "Red") ? sf::Color(200, 45, 45) : sf::Color(235, 205, 145);
        }
        else if (timeOut)
        {
            string w = (timeWinner == "Black") ? "White" : "Red";
            statusText = w + " Wins!";
            dotColor = (timeWinner == "Red") ? sf::Color(200, 45, 45) : sf::Color(235, 205, 145);
        }
        else
        {
            string player = game.getCurrentPlayer();
            string displayName = (player == "Black") ? "White" : "Red";
            statusText = displayName + "'s Turn";
            dotColor = (player == "Red") ? sf::Color(200, 45, 45) : sf::Color(235, 205, 145);
        }

    sf::CircleShape dot(12);
    dot.setPosition(BOARD_X + 140, 44);
    dot.setFillColor(dotColor);
    dot.setOutlineThickness(2);
    dot.setOutlineColor(sf::Color(120, 80, 60));
    window.draw(dot);

    sf::Text text(statusText, font, 20);
    text.setFillColor(sf::Color(240, 217, 181));
    text.setPosition(BOARD_X + 178, 43);
    window.draw(text);
}

void GUI::drawBoard()
{
    // Gold border around the board
    sf::RectangleShape border(sf::Vector2f(TILE_SIZE * 8 + 8, TILE_SIZE * 8 + 8));
    border.setPosition(BOARD_X - 4, BOARD_Y - 4);
    border.setFillColor(sf::Color::Transparent);
    border.setOutlineThickness(3);
    border.setOutlineColor(sf::Color(190, 150, 100));
    window.draw(border);

    sf::RectangleShape square(sf::Vector2f((float)TILE_SIZE, (float)TILE_SIZE));

    for (int row = 0; row < 8; row++)
    {
        for (int col = 0; col < 8; col++)
        {
            square.setPosition((float)(BOARD_X + col * TILE_SIZE), (float)(BOARD_Y + row * TILE_SIZE));

            if ((row + col) % 2 == 0)
                square.setFillColor(sf::Color(232, 204, 156)); // Cream
            else
                square.setFillColor(sf::Color(78, 36, 36)); // Dark burgundy/brown

            window.draw(square);
        }
    }

    // Row numbers (8 down to 1) & column letters (A to H)
    for (int i = 0; i < 8; i++)
    {
        sf::Text rowNum(to_string(8 - i), font, 16);
        rowNum.setFillColor(sf::Color(220, 195, 165));
        rowNum.setPosition((float)(BOARD_X - 28), (float)(BOARD_Y + i * TILE_SIZE + 20));
        window.draw(rowNum);

        char letter = 'A' + i;
        sf::Text colChar(string(1, letter), font, 16);
        colChar.setFillColor(sf::Color(220, 195, 165));
        colChar.setPosition((float)(BOARD_X + i * TILE_SIZE + 24), (float)(BOARD_Y + 8 * TILE_SIZE + 12));
        window.draw(colChar);
    }
}

void GUI::drawSelectionAndMoves()
{
    if (!isSelected)
        return;

    // Highlight selected square
    sf::RectangleShape highlight(sf::Vector2f((float)TILE_SIZE, (float)TILE_SIZE));
    highlight.setFillColor(sf::Color(255, 215, 0, 95));
    highlight.setPosition(
        (float)(BOARD_X + (selectedPosition.col - 1) * TILE_SIZE),
        (float)(BOARD_Y + (selectedPosition.row - 1) * TILE_SIZE));
    window.draw(highlight);

    // Highlight valid destination squares from Game::getLegalMoves()
    LinkedList<Move> &moves = game.getLegalMoves();
    sf::CircleShape dot(8);
    dot.setOrigin(8, 8);
    dot.setFillColor(sf::Color(110, 235, 120, 180));

    for (int i = 0; i < moves.getSize(); i++)
    {
        Move m = moves.getAt(i);
        if (m.getFrom().row == selectedPosition.row &&
            m.getFrom().col == selectedPosition.col)
        {
            Position to = m.getTo();
            dot.setPosition(
                (float)(BOARD_X + (to.col - 1) * TILE_SIZE + TILE_SIZE / 2),
                (float)(BOARD_Y + (to.row - 1) * TILE_SIZE + TILE_SIZE / 2));
            window.draw(dot);
        }
    }
}

void GUI::drawPieces()
{
    Board &board = game.getBoard();
    sf::CircleShape piece(22);
    piece.setOrigin(22, 22);
    piece.setOutlineThickness(3);

    sf::CircleShape innerRing(15);
    innerRing.setOrigin(15, 15);
    innerRing.setFillColor(sf::Color::Transparent);
    innerRing.setOutlineThickness(2);

    for (int row = 0; row < 8; row++)
    {
        for (int col = 0; col < 8; col++)
        {
            Position p{row + 1, col + 1};
            Piece currentPiece = board.getPiece(p);
            string color = currentPiece.getColor();

            if (color == "Empty")
                continue;

            float x = (float)(BOARD_X + col * TILE_SIZE + TILE_SIZE / 2);
            float y = (float)(BOARD_Y + row * TILE_SIZE + TILE_SIZE / 2);

            if (color == "Red")
            {
                piece.setFillColor(sf::Color(185, 35, 35));
                piece.setOutlineColor(sf::Color(110, 15, 15));
                innerRing.setOutlineColor(sf::Color(225, 75, 75));
            }
            else
            {
                // Styled as warm cream/gold pieces to match the reference image
                piece.setFillColor(sf::Color(235, 200, 130));
                piece.setOutlineColor(sf::Color(150, 115, 65));
                innerRing.setOutlineColor(sf::Color(180, 145, 85));
            }

            piece.setPosition(x, y);
            innerRing.setPosition(x, y);
            window.draw(piece);
            window.draw(innerRing);

            // Simple "K" indicator if the piece is a King
            if (currentPiece.isKingPiece())
            {
                sf::Text k("K", font, 20);
                k.setFillColor((color == "Red") ? sf::Color(255, 215, 0) : sf::Color(70, 35, 20));
                k.setPosition(x - 7, y - 13);
                window.draw(k);
            }
        }
    }
}

void GUI::drawButtons()
{
    string labels[] = {
        "New Game", "Undo", "Redo", "Save Game", "Load Game", "Rules", "Exit"};

    for (int i = 0; i < 7; i++)
    {
        float x = 55;
        float y = 100 + i * 62;

        sf::RectangleShape btn(sf::Vector2f(175, 46));
        btn.setPosition(x, y);
        btn.setFillColor(i == 0 ? sf::Color(145, 42, 42) : sf::Color(58, 32, 37));
        btn.setOutlineThickness(1.5f);
        btn.setOutlineColor(sf::Color(190, 150, 100));
        window.draw(btn);

        sf::Text txt(labels[i], font, 19);
        txt.setFillColor(sf::Color(240, 217, 181));
        txt.setPosition(x + 28, y + 11);
        window.draw(txt);
    }
}

void GUI::drawPlayerPanels()
{
    string current = game.getCurrentPlayer();

    // --- Player 1 (Red) Panel ---
    sf::RectangleShape p1(sf::Vector2f(210, 165));
    p1.setPosition(840, 120);
    p1.setFillColor(sf::Color(48, 29, 34));
    p1.setOutlineThickness(current == "Red" ? 3.0f : 1.5f);
    p1.setOutlineColor(current == "Red" ? sf::Color(220, 70, 70) : sf::Color(190, 150, 100));
    window.draw(p1);

    sf::Text p1Title("Player 1 (Red)", font, 20);
    p1Title.setFillColor(sf::Color(240, 217, 181));
    p1Title.setPosition(865, 138);
    window.draw(p1Title);

    sf::CircleShape redIcon(12);
    redIcon.setFillColor(sf::Color(185, 35, 35));
    redIcon.setOutlineThickness(2);
    redIcon.setOutlineColor(sf::Color(110, 15, 15));
    redIcon.setPosition(895, 178);
    window.draw(redIcon);

    sf::Text p1Count("x" + to_string(countPieces("Red")), font, 20);
    p1Count.setFillColor(sf::Color(240, 217, 181));
    p1Count.setPosition(930, 178);
    window.draw(p1Count);

    sf::RectangleShape t1Box(sf::Vector2f(160, 42));
    t1Box.setPosition(865, 222);
    t1Box.setFillColor(sf::Color(35, 20, 24));
    t1Box.setOutlineThickness(1.5f);
    t1Box.setOutlineColor(sf::Color(190, 150, 100));
    window.draw(t1Box);

    sf::Text p1Time(formatTime(redTime), font, 22);
    p1Time.setFillColor(sf::Color(240, 217, 181));
    p1Time.setPosition(902, 230);
    window.draw(p1Time);

    // --- Player 2 (Black) Panel ---
    sf::RectangleShape p2(sf::Vector2f(210, 165));
    p2.setPosition(840, 340);
    p2.setFillColor(sf::Color(48, 29, 34));
    p2.setOutlineThickness(current == "Black" ? 3.0f : 1.5f);
    p2.setOutlineColor(current == "Black" ? sf::Color(235, 200, 130) : sf::Color(190, 150, 100));
    window.draw(p2);

    sf::Text p2Title("Player 2 (White)", font, 20);
    p2Title.setFillColor(sf::Color(240, 217, 181));
    p2Title.setPosition(860, 358);
    window.draw(p2Title);

    sf::CircleShape blkIcon(12);
    blkIcon.setFillColor(sf::Color(235, 200, 130));
    blkIcon.setOutlineThickness(2);
    blkIcon.setOutlineColor(sf::Color(150, 115, 65));
    blkIcon.setPosition(895, 398);
    window.draw(blkIcon);

    sf::Text p2Count("x" + to_string(countPieces("Black")), font, 20);
    p2Count.setFillColor(sf::Color(240, 217, 181));
    p2Count.setPosition(930, 398);
    window.draw(p2Count);

    sf::RectangleShape t2Box(sf::Vector2f(160, 42));
    t2Box.setPosition(865, 442);
    t2Box.setFillColor(sf::Color(35, 20, 24));
    t2Box.setOutlineThickness(1.5f);
    t2Box.setOutlineColor(sf::Color(190, 150, 100));
    window.draw(t2Box);

    sf::Text p2Time(formatTime(blackTime), font, 22);
    p2Time.setFillColor(sf::Color(240, 217, 181));
    p2Time.setPosition(902, 450);
    window.draw(p2Time);
}

void GUI::drawRulesPopup()
{
    if (!showRules)
        return;

    sf::RectangleShape box(sf::Vector2f(460, 260));
    box.setPosition(320, 195);
    box.setFillColor(sf::Color(48, 29, 34));
    box.setOutlineThickness(3);
    box.setOutlineColor(sf::Color(190, 150, 100));
    window.draw(box);

    sf::Text title("Checkers Rules", font, 24);
    title.setFillColor(sf::Color(240, 217, 181));
    title.setPosition(460, 215);
    window.draw(title);

    sf::Text body(
        "- Red moves first, diagonally forward.\n"
        "- Captures are mandatory.\n"
        "- Multi-jumps must be completed.\n"
        "- Reach the opposite end to become a King.\n"
        "- Kings move and capture diagonally both ways.\n\n"
        "Click anywhere to close.",
        font, 17);
    body.setFillColor(sf::Color::White);
    body.setPosition(350, 265);
    window.draw(body);
}

void GUI::handleButtonClick(int index)
{
    switch (index)
    {
    case 0: // New Game
        game.newGame();
        isSelected = false;
        redTime = 600.0f;
        blackTime = 600.0f;
        timeOut = false;
        timeWinner = "None";
        break;
    
        case 1: // Undo
        if (!timeOut)
        {
            game.undo();
            isSelected = false;
        }
        break;
    case 2: // Redo
        if (!timeOut)
        {
            game.redo();
            isSelected = false;
        }
        break;
        case 3: // Save Game
        if (!timeOut)
        {
            if (game.saveGame())
            {
                ofstream tFile("Files/timer.txt");
                if (tFile)
                    tFile << redTime << " " << blackTime;
            }
        }
        break;

    case 4: // Load Game
        if (game.loadGame())
        {
            isSelected = false;
            ifstream tFile("Files/timer.txt");
            if (!(tFile >> redTime >> blackTime))
            {
                redTime = 600.0f;
                blackTime = 600.0f;
            }
            timeOut = false;
            timeWinner = "None";
        }
        break;
    case 5: // Rules
        showRules = !showRules;
        break;
    case 6: // Exit
        window.close();
        break;
    }
}

void GUI::handleMouseClick(sf::Vector2i mousePos)
{
    if (showRules)
    {
        showRules = false;
        return;
    }

    // Check left-side buttons
    for (int i = 0; i < 7; i++)
    {
        float x = 55;
        float y = 100 + i * 62;
        if (mousePos.x >= x && mousePos.x <= x + 175 &&
            mousePos.y >= y && mousePos.y <= y + 46)
        {
            handleButtonClick(i);
            return;
        }
    }
        //prevent any player to move any pieces after the timeis out or the game ended
    if (game.isGameOver() || timeOut)
         return;
    // Check if click is inside the 8x8 board
    if (mousePos.x < BOARD_X || mousePos.x >= BOARD_X + 8 * TILE_SIZE ||
        mousePos.y < BOARD_Y || mousePos.y >= BOARD_Y + 8 * TILE_SIZE)
    {
        isSelected = false;
        return;
    }

    int col = (mousePos.x - BOARD_X) / TILE_SIZE;
    int row = (mousePos.y - BOARD_Y) / TILE_SIZE;
    Position clicked{row + 1, col + 1};

    if (!isSelected)
    {
        // Only select a piece belonging to the current player
        if (game.getBoard().getPiece(clicked).getColor() == game.getCurrentPlayer())
        {
            selectedPosition = clicked;
            isSelected = true;
        }
    }
    else
    {
        // Delegate ALL move validation, captures, promotion, multi-jumps & turn switching to Game
        if (game.playMove(selectedPosition, clicked))
        {
            isSelected = false;
        }
        else if (game.getBoard().getPiece(clicked).getColor() == game.getCurrentPlayer())
        {
            // Clicked another one of your own pieces -> switch selection
            selectedPosition = clicked;
        }
        else
        {
            isSelected = false;
        }
    }
}

void GUI::run()
{
    timerClock.restart();

    while (window.isOpen())
    {
    float dt = timerClock.restart().asSeconds();
        if (!game.isGameOver() && !timeOut && !showRules)
        {
            if (game.getCurrentPlayer() == "Red")
            {
                redTime -= dt;
                if (redTime <= 0)
                {
                    redTime = 0;
                    timeOut = true;
                    timeWinner = "Black";
                    isSelected = false;
                }
            }
            else
            {
                blackTime -= dt;
                if (blackTime <= 0)
                {
                    blackTime = 0;
                    timeOut = true;
                    timeWinner = "Red";
                    isSelected = false;
                }
            }
        }
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::MouseButtonPressed &&
                event.mouseButton.button == sf::Mouse::Left)
            {
                handleMouseClick(sf::Mouse::getPosition(window));
            }
        }

        window.clear(sf::Color(28, 16, 22));

        drawBackground();
        drawTurnBanner();
        drawBoard();
        drawSelectionAndMoves();
        drawPieces();
        drawButtons();
        drawPlayerPanels();
        drawRulesPopup();

        window.display();
    }
}