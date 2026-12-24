#include <iostream>
#include <limits>
#include <random>

int GetRandomNumber(int min, int max);
bool ShowHint(int playerNumber, int secretNumber);

int main()
{
	int secretNumber = GetRandomNumber(1, 100);
	int playerNumber = 0;
	bool isCorrect = false;
	int attempts = 0;

	do
	{
		std::cout << "What is the secret number?\n";

		attempts++;

		if (std::cin >> playerNumber)
		{
			isCorrect = ShowHint(playerNumber, secretNumber);
		}
		else
		{
			// TODO: "12a" is accepted as 12 and leaves "a" in the buffer. Read a full line and validate it.
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			std::cout << "This is not a number\n";
		}
	} while (!isCorrect);

	std::cout << "You needed " << attempts << " attempts" <<"\n";
}

int GetRandomNumber(int min, int max)
{
	static std::random_device rd;

	// One seed so numbers don't repeat
	static std::mt19937 generator(rd());

	std::uniform_int_distribution<int> distribution(min, max);

	return distribution(generator);
}

bool ShowHint(int playerNumber, int secretNumber)
{
	if (playerNumber == secretNumber)
	{
		std::cout << "Congratulations, you guessed it. The number was " << secretNumber << "\n";

		return true;
	}

	if (playerNumber > secretNumber)
	{
		std::cout << "The secret number is lower than your number\n";
	}
	else
	{
		std::cout << "The secret number is higher than your number\n";
	}

	return false;
}