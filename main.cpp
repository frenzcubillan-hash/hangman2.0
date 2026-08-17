#include <iostream>
#include <vector>
#include <string>
#include <set>
#include <cstdlib>
#include <ctime>
#include <cctype>

using namespace std;

enum Category
{
    COUNTRIES = 1,
    ANIMALS,
    FOOD,
    TECHNOLOGY,
    SPORTS,
    MOVIES,
    RANDOM_CATEGORY
};

enum Difficulty
{
    EASY = 1,
    MEDIUM,
    HARD
};

class HangmanGame
{
private:
    vector<string> countries;
    vector<string> animals;
    vector<string> food;
    vector<string> technology;
    vector<string> sports;
    vector<string> movies;

    string secretWord;
    set<char> guessedLetters;

    Category selectedCategory;
    Difficulty selectedDifficulty;

    int mistakes;
    int maxMistakes;

public:

    HangmanGame()
    {
        initializeWords();

        selectedCategory = RANDOM_CATEGORY;
        selectedDifficulty = EASY;

        mistakes = 0;
        maxMistakes = 8;

        srand((unsigned int)time(NULL));
    }

    void initializeWords()
    {
        // Countries
        countries.push_back("china");
        countries.push_back("japan");
        countries.push_back("canada");
        countries.push_back("brazil");
        countries.push_back("france");
        countries.push_back("germany");
        countries.push_back("italy");
        countries.push_back("mexico");
        countries.push_back("philippines");
        countries.push_back("australia");
        countries.push_back("argentina");
        countries.push_back("indonesia");
        countries.push_back("singapore");
        countries.push_back("thailand");
        countries.push_back("netherlands");

        // Animals
        animals.push_back("cat");
        animals.push_back("dog");
        animals.push_back("lion");
        animals.push_back("tiger");
        animals.push_back("bear");
        animals.push_back("horse");
        animals.push_back("monkey");
        animals.push_back("penguin");
        animals.push_back("giraffe");
        animals.push_back("elephant");
        animals.push_back("crocodile");
        animals.push_back("kangaroo");
        animals.push_back("chimpanzee");
        animals.push_back("rhinoceros");

        // Food
        food.push_back("rice");
        food.push_back("pizza");
        food.push_back("burger");
        food.push_back("noodles");
        food.push_back("chicken");
        food.push_back("pancake");
        food.push_back("sandwich");
        food.push_back("spaghetti");
        food.push_back("hamburger");
        food.push_back("chocolate");
        food.push_back("potato");
        food.push_back("cheesecake");
        food.push_back("lasagna");

        // Technology
        technology.push_back("mouse");
        technology.push_back("keyboard");
        technology.push_back("computer");
        technology.push_back("software");
        technology.push_back("hardware");
        technology.push_back("internet");
        technology.push_back("database");
        technology.push_back("algorithm");
        technology.push_back("processor");
        technology.push_back("programming");
        technology.push_back("smartphone");
        technology.push_back("cybersecurity");

        // Sports
        sports.push_back("soccer");
        sports.push_back("tennis");
        sports.push_back("boxing");
        sports.push_back("golf");
        sports.push_back("basketball");
        sports.push_back("baseball");
        sports.push_back("volleyball");
        sports.push_back("swimming");
        sports.push_back("football");
        sports.push_back("badminton");
        sports.push_back("skateboarding");

        // Movies
        movies.push_back("avatar");
        movies.push_back("frozen");
        movies.push_back("titanic");
        movies.push_back("inception");
        movies.push_back("gladiator");
        movies.push_back("interstellar");
        movies.push_back("superman");
        movies.push_back("batman");
        movies.push_back("avengers");
        movies.push_back("transformers");
        movies.push_back("spiderman");
        movies.push_back("jurassicpark");
    }

    void clearScreen()
    {
        system("cls");
    }

    void pauseScreen()
    {
        system("pause");
    }

    void displayTitle()
    {
        cout << "========================================\n";
        cout << "                HANGMAN\n";
        cout << "========================================\n\n";
    }

    void selectCategory()
    {
        int choice;

        while (true)
        {
            clearScreen();
            displayTitle();

            cout << "Select Category\n\n";

            cout << "1. Countries\n";
            cout << "2. Animals\n";
            cout << "3. Food\n";
            cout << "4. Technology\n";
            cout << "5. Sports\n";
            cout << "6. Movies\n";
            cout << "7. Random\n\n";

            cout << "Enter choice: ";
            cin >> choice;

            if (choice >= 1 && choice <= 7)
            {
                selectedCategory = (Category)choice;
                break;
            }

            cout << "\nInvalid choice.\n";
            pauseScreen();
        }
    }

    void selectDifficulty()
    {
        int choice;

        while (true)
        {
            clearScreen();
            displayTitle();

            cout << "Select Difficulty\n\n";

            cout << "1. Easy\n";
            cout << "2. Medium\n";
            cout << "3. Hard\n\n";

            cout << "Enter choice: ";
            cin >> choice;

            if (choice >= 1 && choice <= 3)
            {
                selectedDifficulty = (Difficulty)choice;

                if (selectedDifficulty == EASY)
                {
                    maxMistakes = 8;
                }
                else if (selectedDifficulty == MEDIUM)
                {
                    maxMistakes = 6;
                }
                else
                {
                    maxMistakes = 5;
                }

                break;
            }

            cout << "\nInvalid choice.\n";
            pauseScreen();
        }
    }

    bool isCorrectDifficulty(string word)
    {
        int length = word.length();

        if (selectedDifficulty == EASY)
        {
            return length >= 3 && length <= 6;
        }

        if (selectedDifficulty == MEDIUM)
        {
            return length >= 5 && length <= 9;
        }

        return length >= 8;
    }

    vector<string> getCategoryWords()
    {
        vector<string> words;

        if (selectedCategory == COUNTRIES)
        {
            words = countries;
        }
        else if (selectedCategory == ANIMALS)
        {
            words = animals;
        }
        else if (selectedCategory == FOOD)
        {
            words = food;
        }
        else if (selectedCategory == TECHNOLOGY)
        {
            words = technology;
        }
        else if (selectedCategory == SPORTS)
        {
            words = sports;
        }
        else if (selectedCategory == MOVIES)
        {
            words = movies;
        }
        else if (selectedCategory == RANDOM_CATEGORY)
        {
            words.insert(words.end(), countries.begin(), countries.end());
            words.insert(words.end(), animals.begin(), animals.end());
            words.insert(words.end(), food.begin(), food.end());
            words.insert(words.end(), technology.begin(), technology.end());
            words.insert(words.end(), sports.begin(), sports.end());
            words.insert(words.end(), movies.begin(), movies.end());
        }

        return words;
    }

    void chooseWord()
    {
        vector<string> words = getCategoryWords();
        vector<string> possibleWords;

        for (int i = 0; i < words.size(); i++)
        {
            if (isCorrectDifficulty(words[i]))
            {
                possibleWords.push_back(words[i]);
            }
        }

        // If no words match the chosen difficulty,
        // use the entire category instead.
        if (possibleWords.empty())
        {
            possibleWords = words;
        }

        int index = rand() % possibleWords.size();

        secretWord = possibleWords[index];
    }

    string getCategoryName()
    {
        if (selectedCategory == COUNTRIES)
            return "Countries";

        if (selectedCategory == ANIMALS)
            return "Animals";

        if (selectedCategory == FOOD)
            return "Food";

        if (selectedCategory == TECHNOLOGY)
            return "Technology";

        if (selectedCategory == SPORTS)
            return "Sports";

        if (selectedCategory == MOVIES)
            return "Movies";

        return "Random";
    }

    string getDifficultyName()
    {
        if (selectedDifficulty == EASY)
            return "Easy";

        if (selectedDifficulty == MEDIUM)
            return "Medium";

        return "Hard";
    }

    void drawHangman()
    {
        cout << "  +---+\n";
        cout << "  |   |\n";

        // Head
        if (mistakes >= 1)
            cout << "  |   O\n";
        else
            cout << "  |\n";

        // Arms and body
        if (mistakes == 2)
            cout << "  |   |\n";
        else if (mistakes == 3)
            cout << "  |  /|\n";
        else if (mistakes >= 4)
            cout << "  |  /|\\\n";
        else
            cout << "  |\n";

        // Legs
        if (mistakes == 5)
            cout << "  |  /\n";
        else if (mistakes >= 6)
            cout << "  |  / \\\n";
        else
            cout << "  |\n";

        // Extra damage for hard mode
        if (maxMistakes > 6)
        {
            if (mistakes >= 7)
                cout << "  |   X\n";
            else
                cout << "  |\n";

            if (mistakes >= 8)
                cout << "  |  RIP\n";
            else
                cout << "  |\n";
        }

        cout << "  |\n";
        cout << "__|__\n";
    }

    void displayWord()
    {
        cout << "\nWord: ";

        for (int i = 0; i < secretWord.length(); i++)
        {
            char letter = secretWord[i];

            if (guessedLetters.count(letter))
            {
                cout << letter << " ";
            }
            else
            {
                cout << "_ ";
            }
        }

        cout << "\n";
    }

    void displayGuessedLetters()
    {
        cout << "\nGuessed letters: ";

        if (guessedLetters.empty())
        {
            cout << "None";
        }
        else
        {
            for (set<char>::iterator it = guessedLetters.begin();
                 it != guessedLetters.end();
                 ++it)
            {
                cout << *it << " ";
            }
        }

        cout << "\n";
    }

    void displayGame()
    {
        clearScreen();

        displayTitle();

        cout << "Category: " << getCategoryName() << "\n";
        cout << "Difficulty: " << getDifficultyName() << "\n\n";

        drawHangman();

        displayWord();

        cout << "\nMistakes: "
             << mistakes
             << " / "
             << maxMistakes
             << "\n";

        displayGuessedLetters();
    }

    bool isWordComplete()
    {
        for (int i = 0; i < secretWord.length(); i++)
        {
            if (!guessedLetters.count(secretWord[i]))
            {
                return false;
            }
        }

        return true;
    }

    bool wasAlreadyGuessed(char letter)
    {
        return guessedLetters.count(letter) > 0;
    }

    bool isValidLetter(char letter)
    {
        return isalpha((unsigned char)letter);
    }

    void playRound()
    {
        mistakes = 0;
        guessedLetters.clear();

        chooseWord();

        while (mistakes < maxMistakes && !isWordComplete())
        {
            displayGame();

            char guess;

            cout << "\nEnter a letter: ";
            cin >> guess;

            guess = (char)tolower((unsigned char)guess);

            if (!isValidLetter(guess))
            {
                cout << "\nPlease enter a valid letter.\n";
                pauseScreen();
                continue;
            }

            if (wasAlreadyGuessed(guess))
            {
                cout << "\nYou already guessed that letter.\n";
                pauseScreen();
                continue;
            }

            guessedLetters.insert(guess);

            if (secretWord.find(guess) == string::npos)
            {
                mistakes++;
            }
        }

        displayGame();

        if (isWordComplete())
        {
            cout << "\n========================================\n";
            cout << "              YOU WIN!\n";
            cout << "========================================\n";
            cout << "The word was: " << secretWord << "\n";
        }
        else
        {
            cout << "\n========================================\n";
            cout << "              YOU LOSE!\n";
            cout << "========================================\n";
            cout << "The word was: " << secretWord << "\n";
        }
    }

    bool playAgain()
    {
        char choice;

        cout << "\nPlay again? (Y/N): ";
        cin >> choice;

        choice = (char)tolower((unsigned char)choice);

        return choice == 'y';
    }

    void start()
    {
        do
        {
            selectCategory();
            selectDifficulty();
            playRound();

        } while (playAgain());

        clearScreen();

        cout << "========================================\n";
        cout << "        Thanks for playing!\n";
        cout << "========================================\n";
    }
};

int main()
{
    HangmanGame game;

    game.start();

    return 0;
}