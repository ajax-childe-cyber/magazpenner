#include "Autorization.hpp"
#include "Sellings.hpp"


void ChooseStorage()
{
	std::wstring choose;

	if (isCtorageCreated)
	{
		return;
	}

	while (true)
	{
		system("cls");
		std::wcout << L"\n\n\t\t\t Выбор склада\n\n"
			<< L"1 - Использовать готовый склад\n"
			<< L"2 - Создать пустой склад\n\nВвод: ";
		Getline(choose);

		if (choose == L"1")
		{
			CreateStroge();
			return;
		}
		else if (choose == L"2")
		{
			CreateStroge(1);
			return;
		}
		else
		{
			Err();
		}
	}
}

void Start()
{
	srand(time(NULL));
	cashBox = rand() % 5000 + 10000;
	while (true)
	{
		if (Login()) 
		{
			if (currentStatus == L"SuperAdmin")
			{
				ChooseStorage();
				SuperAdminMenu();
			}
			else if (currentStatus == L"Admin")
			{
				CreateStroge();
				AdminMenu();
			}
			else if (currentStatus == L"User")
			{
				CreateStroge();
				UserMenu();
			}
			else
			{
				std::wcerr << L"_CURRENT_STATUS_LOGIN_ERROR";
			}
		}
		else
		{
			system("cls");
			std::wcout << L"\n\n\n\n\t\t\tВсего доброго!"
				<< L"\n\n\n\n\t\t\t";
			Sleep(1000);
			break;
		}
	}
}

bool Login()
{
	std::wstring login, pass;
	while (true)
	{
		system("cls");
		std::wcout << L"\n\n\n\n\t\t\tДобро пожаловать!"
			<< L"\n\n\n\n\t\t\t   WigMake \n\n\n\t\t"
			<< L"Введите логин или \"exit\" для выхода: ";
		Getline(login);
		if (login == L"exit" || login == L"Exit")
		{
			return false;
		}
		else
		{
			std::wcout << L"Введите пароль: ";
			Getline(pass);
			for (size_t i = 0; i < userSize; i++)
			{
				if (login == loginArr[i] && pass == passArr[i])
				{
					std::wcout << L"Добро пожаловать " << loginArr[i] << L"\n"
						<< L"Ваш уровень доступа: " << statusArr[i] << L"\n";
					currentId = userIdArr[i];
					currentStatus = statusArr[i];
					Sleep(2000);
					return true;
				}
			}
			std::wcout << L"Неверный логин или пароль, введите заново\n";
			Sleep(2000);
		}
		
	}
}

bool LoginOut()
{
	std::wstring choose;
	while (true)
	{
		std::wcout << L"Для подтверждения выхода введите свой пароль либо \"exit\" для возврата в меню: ";
		Getline(choose);
		if (choose == L"exit" || choose == L"Exit")
		{
			return false;

		}
		else if (choose == passArr[currentId] || choose == passArr[0])
		{
			return true;
		}
		else
		{
			Err();
		}
	}
}

void SuperAdminMenu()
{
	std::wstring choose;
	while (true)
	{
		system("cls");
		std::wcout << L"\n\n\t\t\t Меню супер админа\n\n";
		std::wcout << L"1 - Начать продажу\n";
		std::wcout << L"2 - Показать склад\n";
		std::wcout << L"3 - Пополнить товары\n";
		std::wcout << L"4 - Списать товары\n";
		std::wcout << L"5 - Изменить цены\n";
		std::wcout << L"6 - Редактировать склад\n";
		std::wcout << L"7 - Редактирование сотрудников\n";
		std::wcout << L"8 - Отчёт о прибыли\n";
		std::wcout << L"9 - Выход\n";
		std::wcout << L"Ввод: ";
		Getline(choose);

		if (choose == L"1" && sizeSt > 0)
		{
			Selling();
		}
		else if (choose == L"2" && sizeSt > 0)
		{
			ShopStorage(); system("pause");
		}
		else if (choose == L"3" && sizeSt > 0)
		{
			AddProduct();
		}
		else if (choose == L"4" && sizeSt > 0)
		{
			RemoveProduct();
		}
		else if (choose == L"5" && sizeSt > 0)
		{
			ChangePrice();
		}
		else if (choose == L"6")
		{
			ChangeStorage();
		}
		else if (choose == L"7")
		{
			ChangeAccount();
		}
		else if (choose == L"8")
		{
			ShowIncome();
		}
		else if (choose == L"9")
		{
			std::wcout << L"\nВыход из редактора склада\n\n";
			Sleep(1500);
			break;
		}
		else
		{
			Err();
		}

	}
}

void AdminMenu()
{

		std::wstring choose;
		while (true)
		{
			system("cls");
			std::wcout << L"\n\n\t\t\t Меню админа\n\n";
			std::wcout << L"1 - Начать продажу\n";
			std::wcout << L"2 - Показать склад\n";
			std::wcout << L"3 - Пополнить товары\n";
			std::wcout << L"4 - Списать товары\n";
			std::wcout << L"5 - Редактирование сотрудников\n";
			std::wcout << L"6 - Отчёт о прибыли\n";
			std::wcout << L"7 - Выход\n";
			std::wcout << L"Ввод: ";
			Getline(choose);

			if (choose == L"1" && sizeSt > 0)
			{
				Selling();
			}
			else if (choose == L"2" && sizeSt > 0)
			{
				ShopStorage(); system("pause");
			}
			else if (choose == L"3" && sizeSt > 0)
			{
				AddProduct();
			}
			else if (choose == L"4" && sizeSt > 0)
			{
				RemoveProduct();
			}
			else if (choose == L"5")
			{
				ChangeAccount();
			}
			else if (choose == L"6")
			{
				ShowIncome();
			}
			else if (choose == L"7")
			{
				std::wcout << L"\nВыход из редактора склада\n\n";
				Sleep(1500);
				break;
			}
			else
			{
				Err();
			}

		}
}

void UserMenu()

{

	std::wstring choose;
	while (true)
	{
		system("cls");
		std::wcout << L"\n\n\t\t\t Меню сотрудника\n\n";
		std::wcout << L"1 - Начать продажу\n";
		std::wcout << L"2 - Показать склад\n";
		std::wcout << L"3 - Отчёт о прибыли\n";
		std::wcout << L"4 - Выход\n";
		std::wcout << L"Ввод: ";
		Getline(choose);

		if (choose == L"1" && sizeSt > 0)
		{
			Selling();
		}
		else if (choose == L"2" && sizeSt > 0)
		{
			ShopStorage(); system("pause");
		}
		else if (choose == L"3")
		{
			ShowIncome();
		}
		else if (choose == L"4")
		{
			std::wcout << L"\nВыход из редактора склада\n\n";
			Sleep(1500);
			break;
		}
		else
		{
			Err();
		}

	}
}
