#include <iostream>
#include "circular_list.cpp"
#include "doubly_list.cpp"
#include "xor_list.cpp"

int main() {
	const char* file = "data.txt";
	while (true) {
		std::cout << "\nВыберите алгоритм:\n";
		std::cout << "1 - Кольцевой однонаправленный список\n";
		std::cout << "2 - Двусвязный список\n";
		std::cout << "3 - XOR-список\n";
		std::cout << "0 - Выход\n> ";

		int choice = -1;
		if (!(std::cin >> choice)) {
			std::cin.clear();
			std::cin.ignore(10000, '\n');
			continue;
		}
		if (choice == 0) break;

		switch (choice) {
			case 1:
				run_circular(file);
				break;
			case 2:
				run_doubly(file);
				break;
			case 3:
				run_xor(file);
				break;
			default:
				std::cout << "Неверный выбор. Повторите.\n";
		}
	}
	return 0;
}
