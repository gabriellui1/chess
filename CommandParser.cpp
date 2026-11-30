// TODO: need to split helper methods into different files and include these files or make them static

#include "CommandParser.h"
#include <sstream>
#include <iostream>
#include "Helper.h"

// does not modify command except for type
bool isWordValid(std::istringstream &iss, std::string &word, Command &cmd, const std::vector<std::string> validWords = {}, bool readWord = true)
{
    bool wordExists = true;
    if (readWord)
        wordExists = static_cast<bool>(iss >> word);

    if (!wordExists || iss.fail() || (!validWords.empty() && findIndex(validWords, toLower(word)) == -1))
    {
        cmd.type = CommandType::Invalid;
        return false;
    }

    return true;
}

// modifies square, does not take cmd
bool parseSquare(const std::string word, Position &square)
{
    if (word.size() != 2)
        return false;
    int index = findCharIndex("abcdefgh", toLower(word[0]));
    if (index == -1 || word[1] - '1' < 0 || word[1] - '1' > 7)
        return false;
    square.col = index;
    square.row = word[1] - '1';
    return true;
}

bool isSquareValid(std::istringstream &iss, std::string &word, Position &square)
{
    iss >> word;
    return parseSquare(word, square);
}

Command CommandParser::parseMenu(const std::string &command) const
{
    Command cmd;
    std::istringstream iss(command);
    std::string word;

    if (!isWordValid(iss, word, cmd))
        return cmd;

    word = toLower(word);
    if (word == "game" || word == "g")
    {
        bool wordExists = static_cast<bool>(iss >> word);
        if (!wordExists || iss.fail())
        {
            cmd.type = CommandType::Game;
            cmd.whiteSpec = PlayerType::Human;
            cmd.blackSpec = PlayerType::Human;
            return cmd;
        }
        std::vector<std::string> validWords({"human", "computer1", "computer2", "computer3", "computer4"});

        if (!isWordValid(iss, word, cmd, validWords, false))
        {
            cmd.errMessages.push_back("Not a valid player type for white.");
            return cmd;
        }
        cmd.whiteSpec = stringToPlayer(word);

        if (!isWordValid(iss, word, cmd, validWords))
        {
            cmd.errMessages.push_back("Not a valid player type for black.");
            return cmd;
        }
        cmd.blackSpec = stringToPlayer(word);
        if (iss >> word)
        {
            if (toLower(word) != "undo")
            {
                cmd.errMessages.push_back("Usage: game [white] [black] [undo]");
                return cmd;
            }
            cmd.undoEnabled = true;
        }
        cmd.type = CommandType::Game;
        return cmd;
    }

    else if (word == "setup")
    {
        cmd.type = CommandType::Setup;
        return cmd;
    }
    else if (word == "pgn")
    {
        cmd.type = CommandType::PGN;
        return cmd;
    }

    return cmd;
}

Command CommandParser::parseGame(const std::string &command) const
{
    Command cmd{};
    std::istringstream iss(command);
    std::string word;

    if (!isWordValid(iss, word, cmd))
        return cmd;

    word = toLower(word);
    if (word == "move" || word == "m")
    {

        // move can be called with no arguments, or it can be called with a source and destination
        bool sourceExists = static_cast<bool>(iss >> word);
        if (!sourceExists || iss.fail())
        {
            cmd.type = CommandType::Move;
            return cmd;
        }

        if (!parseSquare(word, cmd.from))
        {
            cmd.errMessages.push_back("Invalid source square");
            return cmd;
        }

        if (!isSquareValid(iss, word, cmd.to))
        {
            cmd.errMessages.push_back("Invalid destination square");
            return cmd;
        }

        std::vector<std::string> validWords({"q",
                                             "r",
                                             "b",
                                             "n"});

        bool wordExists = static_cast<bool>(iss >> word);
        if (!wordExists || iss.fail())
        {
            cmd.type = CommandType::Move;
            return cmd;
        }

        if (!isWordValid(iss, word, cmd, validWords, false))
        {
            cmd.errMessages.push_back("Not a valid promotion piece.");
            return cmd;
        }

        cmd.piece = charToPiece(word[0]);
        cmd.type = CommandType::Move;
        return cmd;
    }
    if (word == "undo")
    {
        cmd.type = CommandType::Undo;
        return cmd;
    }

    if (word == "resign")
    {
        cmd.type = CommandType::Resign;
        return cmd;
    }
    if (word == "pgn")
    {
        cmd.type = CommandType::PGN;
        return cmd;
    }
    if (word == "fen")
    {
        cmd.type = CommandType::FEN;
        return cmd;
    }

    return cmd;
}

Command CommandParser::parseSetup(const std::string &command) const
{
    Command cmd{};
    std::istringstream iss(command);
    std::string word;

    if (!isWordValid(iss, word, cmd))
        return cmd;

    word = toLower(word);
    if (word == "+")
    {
        std::vector<std::string> validWords({"q",
                                             "r",
                                             "b",
                                             "n",
                                             "k",
                                             "p"});

        if (!isWordValid(iss, word, cmd, validWords))
        {
            cmd.errMessages.push_back("Not a valid piece type.");
            return cmd;
        }
        cmd.piece = charToPiece(word[0]);
        cmd.color = toLower(word[0]) == word[0] ? Color::Black : Color::White;

        if (!isSquareValid(iss, word, cmd.square))
        {
            cmd.errMessages.push_back("Not a valid piece square.");
            return cmd;
        }

        cmd.type = CommandType::Place;
        return cmd;
    }

    if (word == "-")
    {
        if (!isSquareValid(iss, word, cmd.square))
        {
            cmd.errMessages.push_back("Not a valid square.");
            return cmd;
        }

        cmd.type = CommandType::Remove;
        return cmd;
    }

    if (word == "=")
    {
        std::vector<std::string> validWords({"white", "black"});

        if (!isWordValid(iss, word, cmd, validWords))
        {
            cmd.errMessages.push_back("Change turn to a valid color.");
            return cmd;
        }
        cmd.color = toLower(word) == "white" ? Color::White : Color::Black;

        cmd.type = CommandType::SetTurn;
        return cmd;
    }

    if (word == "done")
    {
        cmd.type = CommandType::Done;
        return cmd;
    }

    if (word == "clear")
    {
        cmd.type = CommandType::Clear;
        return cmd;
    }

    if (word == "loadstart")
    {
        cmd.type = CommandType::LoadStart;
        return cmd;
    }
    return cmd;
}

Command CommandParser::parse(const std::string &line, GameState state) const
{

    // the only command which is intended to be case sensitive is place command +
    // parse is intended to ignore extra arguments
    Command cmd{};

    std::istringstream iss(line);
    std::string word = "";
    iss >> word;
    word = toLower(word);
    if (word == "help")
    {
        cmd.type = CommandType::Help;
        return cmd;
    }
    if (word == "quit")
    {
        cmd.type = CommandType::Quit;
        return cmd;
    }

    Command menuCommand = parseMenu(line);
    Command gameCommand = parseGame(line);
    Command setupCommand = parseSetup(line);

    // when you in wrong state
    if (state != GameState::Menu && menuCommand.type != CommandType::Invalid && gameCommand.type == CommandType::Invalid && setupCommand.type == CommandType::Invalid)
    {
        cmd.type = CommandType::Invalid;
        if (state == GameState::Game)
            cmd.errMessages.push_back("Game mode is currently running. Please end it first.");
        else if (state == GameState::Setup)
            cmd.errMessages.push_back("Setup mode is currently running. Please end it first.");
        return cmd;
    }
    if (gameCommand.type == CommandType::Undo && state != GameState::Game)
    {
        cmd.type = CommandType::Invalid;
        cmd.errMessages.push_back("Undo is only available during a game.");
        return cmd;
    }
    if (state != GameState::Game && gameCommand.type != CommandType::Invalid && menuCommand.type == CommandType::Invalid && setupCommand.type == CommandType::Invalid)
    {
        cmd.type = CommandType::Invalid;
        if (state == GameState::Setup)
            cmd.errMessages.push_back("Setup mode is still active, please enter game mode.");
        else if (state == GameState::Menu)
            cmd.errMessages.push_back("Please start a game first.");
        return cmd;
    }
    if (state != GameState::Setup && setupCommand.type != CommandType::Invalid && menuCommand.type == CommandType::Invalid && gameCommand.type == CommandType::Invalid)
    {
        cmd.type = CommandType::Invalid;
        if (state == GameState::Game)
            cmd.errMessages.push_back("Game mode is currently running. Please end it first.");
        else if (state == GameState::Menu)
            cmd.errMessages.push_back("Please enter setup mode first.");
        return cmd;
    }

    switch (state)
    {
    case GameState::Menu:
        cmd = menuCommand;
        break;
    case GameState::Game:
        cmd = gameCommand;
        break;
    case GameState::Setup:
        cmd = setupCommand;
        break;
    }
    if (cmd.errMessages.empty() && cmd.type == CommandType::Invalid)
    {
        cmd.errMessages.push_back("Invalid command \"" + word + "\"");
    }
    return cmd;
}
