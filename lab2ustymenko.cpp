// Обчислення значень функції на заданому проміжку

#include <iostream> // введення cin і виведення cout
#include <iomanip>  // оформлення таблиці
#include <sstream>  // перевірка введеного тексту
#include <string>   // зберігання тексту
#include <cmath>    // функції floor та isfinite
#include <stdexcept> // стандартні винятки

#ifdef _WIN32
#include <windows.h> // налаштування консолі windows
#endif

using namespace std; // дозволяє писати cout, cin і string коротше

int language = 1; // зберігає номер мови

// вибирає український або англійський текст
string message(string uk, string en) {
	return language == 1 ? uk : en;
}

// виводить заголовок між розділювачами
void showTitle(string uk, string en) {
	cout << "\n============================================================\n";
	cout << "  " << message(uk, en) << '\n';
	cout << "============================================================\n";
}
// показує формулу та пояснює позначення
void showFormula() {
	cout << message("  При x < -3:\n", "  For x < -3:\n");
	cout << "  y = SUM[i=1..n] ((i + x)^2 / (2*i))\n\n";

	cout << message("  При x >= -3:\n", "  For x >= -3:\n");
	cout << "  y = PROD[j=1..n-1] (SUM[i=2..n+1] (i + i/j - j)^2)\n\n";

	cout << message(
		"  SUM - сума, PROD - добуток, ^2 - квадрат\n",
		"  SUM - sum, PROD - product, ^2 - square\n");
}

// Зчитує один рядок. Якщо потік закритий, завершуємо роботу в main.
string readLine() {
	string line;
	if (!getline(cin, line))
		throw ios_base::failure("Input closed");
	return line;
}

// чекає натискання enter
void waitForEnter() {
	cout << message(
		"\nНатисніть Enter, щоб повернутися до меню...",
		"\nPress Enter to return to the menu...");

	readLine();
	cout << '\n';
}
// Перевіряє весь рядок, щоб не прийняти, наприклад, "5abc" за 5.
double checkValidInput(const string& line) {
	istringstream input(line);
	double number;
	char extra;
	if (!(input >> number) || (input >> extra) || !isfinite(number))
		throw invalid_argument(message("Введіть число.", "Enter a number."));
	return number;
}

double readNumber(const string& prompt) {
	while (true) {
		cout << prompt;
		try {
			return checkValidInput(readLine());
		}
		catch (const invalid_argument& error) {
			cout << "[!] " << error.what() << '\n';
		}
	}
}

// Перевіряє межі діапазону.
void checkRange(double startX, double endX) {
	if (!isfinite(startX) || !isfinite(endX) || endX < startX)
		throw invalid_argument(message("Кінцеве x має бути >= початкового x.",
			"Ending x must be >= starting x."));
	if (!isfinite(endX - startX))
		throw invalid_argument(message("Діапазон надто великий.", "Range too large."));
}

// Перевіряє крок і повертає кількість інтервалів між рядками таблиці.
int checkStep(double startX, double endX, double step) {
	if (!isfinite(step) || step <= 0)
		throw invalid_argument(message("Крок має бути більшим за нуль.",
			"The step must be greater than zero."));
	if (startX < endX && startX + step == startX)
		throw invalid_argument(message("Крок надто малий.", "Step too small."));

	double intervals = (endX - startX) / step;
	// Допуск компенсує похибку ділення дробових чисел.
	if (!isfinite(intervals) || intervals + 1e-9 >= 1000)
		throw invalid_argument(message("Максимум 1000 рядків. Збільште крок.",
			"Maximum 1000 rows. Increase the step."));
	return int(floor(intervals + 1e-9));
}

// Перевіряє n до перетворення на int, щоб не втратити дробову частину.
void checkValidParams(double n) {
	if (!isfinite(n) || n < 2 || n > 100 || n != floor(n))
		throw invalid_argument(message("Введіть ціле n від 2 до 100.",
			"Enter an integer n from 2 to 100."));
}

// обчислює y за формулою
double calculate(double x, int n) {
	checkValidParams(n);
	if (!isfinite(x))
		throw invalid_argument(message("Некоректне x.", "Invalid x."));

	double y = 0; // початкове значення суми
	if (x < -3) {
		// перебирає i від 1 до n
		for (int i = 1; i <= n; i++)
			y += (i + x) * (i + x) / (2.0 * i); // додає доданок до y
	}
	else {
		y = 1; // початкове значення добутку

		// перебирає j від 1 до n - 1
		for (int j = 1; j < n; j++) {
			double sum = 0; // нова сума для кожного j

			// перебирає i від 2 до n + 1
			for (int i = 2; i <= n + 1; i++) {
				double term = i + double(i) / j - j;
				sum += term * term; // додає квадрат виразу до суми
			}

			y *= sum; // множить y на отриману суму
		}
	}

	if (!isfinite(y))
		throw overflow_error(message("Переповнення", "Overflow"));
	return y; // повертає результат
}
void chooseLanguage() {
	showTitle("ВІТАЄМО! / WELCOME!", "ВІТАЄМО! / WELCOME!");

	cout << "  1 - Українська\n";
	cout << "  2 - English\n";
	cout << "------------------------------------------------------------\n";

	double choice; // зберігає вибір користувача

	// повторює вибір мови до правильного введення
	do {
		choice = readNumber("Мова / Language [1-2]: ");

		if (choice != 1 && choice != 2)
			cout << "Оберіть 1 або 2 / Choose 1 or 2\n";

	} while (choice != 1 && choice != 2);

	language = int(choice); // зберігає номер вибраної мови
}

int showMenu() {
	double choice;
	showTitle("КАЛЬКУЛЯТОР ФУНКЦІЇ", "FUNCTION CALCULATOR");

	cout << message(
		"  Вітаємо! Програма допоможе обчислити y для значень x\n"
		"  у вибраному діапазоні та покаже результати в таблиці\n"
		"  Задайте початкове x, кінцеве x, крок і n\n\n",
		"  Welcome! This program calculates y for values of x\n"
		"  in your chosen range and displays a results table\n"
		"  Enter the starting x, ending x, step and n\n\n");

	showFormula();

	cout << "\n------------------------------------------------------------\n";

	do {
		choice = readNumber(message(
			"Ваш вибір [0-2]: ",
			"Your choice [0-2]: "));

		if (choice != 0 && choice != 1 && choice != 2)
			cout << message(
				"[!] Оберіть 0, 1 або 2\n",
				"[!] Choose 0, 1 or 2\n");

	} while (choice != 0 && choice != 1 && choice != 2);
	return int(choice);
}

void showHelp() {
	showTitle("ДОВІДКА ТА ОБМЕЖЕННЯ", "HELP AND CONSTRAINTS");

	cout << message(
		"  Початкове x - початок діапазону\n"
		"  Кінцеве x - кінець діапазону\n"
		"  Крок - на скільки збільшується x\n"
		"  n - визначає межі сум і добутку у формулі\n\n"
		"  Правила введення:\n"
		"  - початкове x <= кінцевого x\n"
		"  - крок > 0\n"
		"  - n - ціле число від 2 до 100\n"
		"  - дробові числа вводяться через крапку\n"
		"  - максимум 1000 рядків результатів\n\n"
		"  Якщо помилитеся, програма попросить виправити\n"
		"  значення, кількість спроб не обмежена\n\n"
		"  Приклад: початкове x = -4, кінцеве x = -2\n"
		"  Крок = 1, n = 2\n"
		"  Для x = -4, -3, -2 отримаємо y = 5.5, 34, 34\n\n"
		"  При x >= -3 результат залежить лише від n\n"
		"  Надто великий результат позначається як переповнення\n",
		"  Starting x - the beginning of the range\n"
		"  Ending x - the end of the range\n"
		"  Step - how much x increases each time\n"
		"  n - sets the sum and product limits in the formula\n\n"
		"  Input rules:\n"
		"  - starting x <= ending x\n"
		"  - step > 0\n"
		"  - n must be an integer from 2 to 100\n"
		"  - use a decimal point for fractional numbers\n"
		"  - maximum 1000 result rows\n\n"
		"  If you make a mistake, you can correct the value\n"
		"  There is no limit on the number of attempts\n\n"
		"  Example: starting x = -4, ending x = -2\n"
		"  Step = 1, n = 2\n"
		"  For x = -4, -3, -2 we get y = 5.5, 34, 34\n\n"
		"  For x >= -3, the result depends only on n\n"
		"  A result that is too large is marked as overflow\n");
}

void readInput(double& startX, double& endX, double& step, int& n) {
	showTitle("ВВЕДЕННЯ ДАНИХ", "INPUT PARAMETERS");

	cout << message(
		"  Початкове x <= кінцевого x, крок > 0\n"
		"  n - ціле число від 2 до 100\n"
		"  Використовуйте крапку для дробових чисел\n\n",
		"  Starting x <= ending x, step > 0\n"
		"  n must be an integer from 2 to 100\n"
		"  Use a decimal point for fractional numbers\n\n");

	// вводить початок діапазону
	startX = readNumber(message(
		"Початкове x: ", "Starting x: "));

	// У разі помилки повторюємо лише введення відповідного параметра.
	while (true) {
		try {
			endX = readNumber(message("Кінцеве x: ", "Ending x: "));
			checkRange(startX, endX);
			break;
		}
		catch (const invalid_argument& error) {
			cout << "[!] " << error.what() << '\n';
		}
	}

	while (true) {
		try {
			step = readNumber(message("Крок: ", "Step: "));
			checkStep(startX, endX, step);
			break;
		}
		catch (const invalid_argument& error) {
			cout << "[!] " << error.what() << '\n';
		}
	}

	while (true) {
		try {
			double value = readNumber(message("Ціле n (2..100): ", "Integer n (2..100): "));
			checkValidParams(value);
			n = int(value);
			break;
		}
		catch (const invalid_argument& error) {
			cout << "[!] " << error.what() << '\n';
		}
	}
}

void printTable(double startX, double endX, double step, int n) {
	checkRange(startX, endX);
	int steps = checkStep(startX, endX, step);
	showTitle("РЕЗУЛЬТАТИ ОБЧИСЛЕННЯ", "CALCULATION RESULTS");

	cout << setprecision(10); // виводить до 10 значущих цифр

	cout << "  n = " << n
		<< message("  |  крок = ", "  |  step = ")
		<< step << "\n\n";

	// виводить заголовки та задає ширину стовпців
	cout << "  " << setw(18) << "x"
		<< "  |" << setw(22) << "y" << '\n';

	cout << "  --------------------+----------------------\n";

	// перебирає значення x від початкового
	for (int k = 0; k <= steps; k++) {
		double x = startX + k * step; // обчислює поточне x

		if (x > endX) x = endX; // виправляє вихід за межу через похибку


		cout << "  " << setw(18) << x << "  |";
		try {
			double y = calculate(x, n);
			cout << setw(22) << y;
		}
		catch (const overflow_error& error) {
			// Позначаємо цей рядок і продовжуємо обчислення.
			cout << "  " << error.what();
		}
		cout << '\n';
	}
	cout << "  --------------------+----------------------\n";

	cout << message(
		"\n[OK] Обчислення завершено!\n",
		"\n[OK] Calculation complete!\n");
}

int main() {
#ifdef _WIN32
	SetConsoleOutputCP(CP_UTF8);
	SetConsoleCP(CP_UTF8);
#endif

	try {
		chooseLanguage();
		while (true) {
			int choice = showMenu();
			if (choice == 0) break;

			if (choice == 2) {
				showHelp();
			}
			else {
				double startX, endX, step;
				int n;
				readInput(startX, endX, step, n);
				printTable(startX, endX, step, n);
			}
			waitForEnter();
		}
	}
	catch (const ios_base::failure& error) {
		if (!cin.eof()) {
			cerr << error.what() << '\n';
			return 1;
		}
	}
	catch (const exception& error) {
		cerr << "[!] " << error.what() << '\n';
		return 1;
	}

	showTitle("ДО ПОБАЧЕННЯ!", "GOODBYE!");

	cout << message(
		"  Дякуємо за користування програмою!\n\n",
		"  Thank you for using the program!\n\n");

	return 0; // завершує програму
}
