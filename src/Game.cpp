#include "../include/Game.h"

Game::Game()
{
    newGame();
}

void Game::newGame()
{
    board.reset();
    currentPlayer = "Red";
    gameOver = false;
    winner = "None";
    multiJumpInProgress = false;
    undoStack.clear();
    redoStack.clear();
    legalMoves = moveGenerator.generateLegalMoves(board, currentPlayer);
}

bool Game::checkGameOver()
{
    if (legalMoves.isEmpty())
    {
        gameOver = true;
        if (currentPlayer == "Red")
            winner = "Black";
        else
            winner = "Red";
    }
    else
    {
        gameOver = false;
        winner = "None";
    }
    return gameOver;
}

bool Game::loadSnapshotFromFile(ifstream &file, GameSnapshot &snp)
{
    if (!(file >> snp.savedPlayer >> snp.gameOver >> snp.winner))
    {
        return false;
    }

    if ((snp.savedPlayer != "Red" && snp.savedPlayer != "Black") ||
        (snp.winner != "Red" && snp.winner != "Black" && snp.winner != "None"))
    {
        return false;
    }

    for (int i = 1; i <= 8; i++)
    {
        for (int j = 1; j <= 8; j++)
        {
            Position p{i, j};

            string piece;
            if (!(file >> piece))
            {
                return false;
            }

            snp.board.removePiece(p);

            if (piece == "E")
            {
                continue;
            }
            else if (piece == "R")
            {
                snp.board.setPiece(p, "Red", false);
            }
            else if (piece == "B")
            {
                snp.board.setPiece(p, "Black", false);
            }
            else if (piece == "RK")
            {
                snp.board.setPiece(p, "Red", true);
            }
            else if (piece == "BK")
            {
                snp.board.setPiece(p, "Black", true);
            }
            else
            {
                return false;
            }
        }
    }

    return true;
}

bool Game::loadGame()
{
    ifstream file("Files/game.txt");

    if (!file.is_open())
    {
        return false;
    }

    // Loading current game state

    GameSnapshot snp;

    if (!loadSnapshotFromFile(file, snp))
    {
        return false;
    }

    board = snp.board;
    currentPlayer = snp.savedPlayer;
    gameOver = snp.gameOver;
    winner = snp.winner;

    undoStack.clear();
    redoStack.clear();

    string label;
    int n;

    // Loading undo stack

    if (!(file >> label >> n) || label != "UNDO" || n < 0)
    {
        return false;
    }

    for (int i = 0; i < n; i++)
    {
        GameSnapshot s;

        if (!loadSnapshotFromFile(file, s))
        {
            return false;
        }

        undoStack.push(s);
    }

    // Loading redo stack

    if (!(file >> label >> n) || label != "REDO" || n < 0)
    {
        return false;
    }

    for (int i = 0; i < n; i++)
    {
        GameSnapshot s;

        if (!loadSnapshotFromFile(file, s))
        {
            return false;
        }

        redoStack.push(s);
    }

    legalMoves = moveGenerator.generateLegalMoves(board, currentPlayer);
    multiJumpInProgress = false;

    return true;
}

void Game::saveSnapshotinFile(ofstream &outFile, GameSnapshot &snp) // sending outfile too because it was declared in the other function
{
    outFile << snp.savedPlayer << endl
            << snp.gameOver << ' ' << snp.winner << endl;

    for (int i = 1; i <= 8; i++)
    {
        for (int j = 1; j <= 8; j++)
        {
            Position p{i, j};
            Piece piece = snp.board.getPiece(p);

            if (piece.getColor() == "Red" && piece.isKingPiece() == false)
                outFile << "R ";
            else if (piece.getColor() == "Black" && piece.isKingPiece() == false)
                outFile << "B ";
            else if (piece.getColor() == "Red" && piece.isKingPiece() == true)
                outFile << "RK ";
            else if (piece.getColor() == "Black" && piece.isKingPiece() == true)
                outFile << "BK ";
            else
                outFile << "E ";
        }
        outFile << endl;
    }
}

bool Game::saveGame()
{
    if (multiJumpInProgress)
    {
        return false;
    }

    ofstream outFile("Files/game.txt");
    if (!outFile)
    {
        return false;
    }

    // saving last snapshot played

    GameSnapshot s{board, currentPlayer, gameOver, winner};

    saveSnapshotinFile(outFile, s);

    // saving undo stack

    outFile << endl;

    Stack<GameSnapshot> undoStack2;
    Stack<GameSnapshot> redoStack2;

    while (!undoStack.isEmpty())
    {
        undoStack2.push(undoStack.pop());
    }

    outFile << "UNDO " << undoStack2.getSize() << endl
            << endl;

    int n = undoStack2.getSize();

    for (int t = 0; t < n; t++)
    {
        GameSnapshot snp = undoStack2.top();
        undoStack.push(undoStack2.pop()); // putting it back into main undo stack

        saveSnapshotinFile(outFile, snp);
    }

    // doing same with redo stack

    outFile << endl;
    while (!redoStack.isEmpty())
    {
        redoStack2.push(redoStack.pop());
    }

    outFile << "REDO " << redoStack2.getSize() << endl
            << endl;

    n = redoStack2.getSize();

    for (int t = 0; t < n; t++)
    {
        GameSnapshot snp = redoStack2.top();
        redoStack.push(redoStack2.pop());

        saveSnapshotinFile(outFile, snp);
    }

    return true;
}

void Game::saveSnapShot()
{
    pendingSnap.board = board;
    pendingSnap.gameOver = gameOver;
    pendingSnap.savedPlayer = currentPlayer;
    pendingSnap.winner = winner;
}
void Game::finishTurn()
{
    undoStack.push(pendingSnap); // b save el board abl ma el player yl3b 3alashan lama a3ml undo arga3 l elprevious turn

    multiJumpInProgress = false;

    if (currentPlayer == "Red")
        currentPlayer = "Black";
    else
        currentPlayer = "Red";

    legalMoves = moveGenerator.generateLegalMoves(board, currentPlayer);
    checkGameOver();
}
Board &Game::getBoard()
{
    return board;
}

string Game::getCurrentPlayer()
{
    return currentPlayer;
}

string Game::getWinner()
{
    return winner;
}

LinkedList<Move> &Game::getLegalMoves()
{
    return legalMoves;
}

bool Game::isGameOver()
{
    return gameOver;
}

bool Game::undo()
{
    if (multiJumpInProgress || undoStack.isEmpty())
        return false;

    redoStack.push({board, currentPlayer, gameOver, winner});

    GameSnapshot previous = undoStack.pop();

    board = previous.board;
    currentPlayer = previous.savedPlayer;
    gameOver = previous.gameOver;
    winner = previous.winner;

    legalMoves = moveGenerator.generateLegalMoves(board, currentPlayer);

    return true;
}

bool Game::redo()
{
    if (multiJumpInProgress || redoStack.isEmpty())
        return false;

    undoStack.push({board, currentPlayer, gameOver, winner});

    GameSnapshot next = redoStack.pop();

    board = next.board;
    currentPlayer = next.savedPlayer;
    gameOver = next.gameOver;
    winner = next.winner;

    legalMoves = moveGenerator.generateLegalMoves(board, currentPlayer);

    return true;
}

bool Game::playMove(Position from, Position to)
{
    // 1) Game over? Nobody can move.
    if (gameOver)
        return false;

    // 2) Is this move on the list of allowed moves? If not, refuse it.
    Move move;
    bool found = false;
    for (int i = 0; i < legalMoves.getSize(); i++)
    {
        Move allowed = legalMoves.getAt(i);
        if (allowed.getFrom().row == from.row && allowed.getFrom().col == from.col &&
            allowed.getTo().row == to.row && allowed.getTo().col == to.col)
        {
            move = allowed;
            found = true;
            break;
        }
    }
    if (!found)
        return false;

    // 3) Save the game for Undo (only at the start of a turn).
    if (!multiJumpInProgress)
    {
        saveSnapShot();
        redoStack.clear();
    }

    // 4) Move the piece. If it jumped, remove the enemy piece.
    board.movePiece(from, to);
    if (move.isCaptureMove())
        board.removePiece(move.getCapturedPosition());

    // 5) Reached the last row? Make it a King (Red: row 1, Black: row 8).
    Piece piece = board.getPiece(to);
    bool becameKing = false;
    if (!piece.isKingPiece() &&
        ((piece.getColor() == "Red" && to.row == 1) ||
         (piece.getColor() == "Black" && to.row == 8)))
    {
        board.getPiece(to).promote();
        becameKing = true;
    }

    // 6) Ate a piece and can eat again? The same piece must continue.
    if (move.isCaptureMove() && !becameKing)
    {
        LinkedList<Move> more = moveGenerator.getCaptures(board, to);
        if (!more.isEmpty())
        {
            multiJumpInProgress = true;
            forcedPiece = to;
            legalMoves = more;
            return true; // same player plays again
        }
    }

    // 7) Otherwise the turn is over.
    multiJumpInProgress = false;
    finishTurn();
    return true;
}

Game::~Game()
{
}
