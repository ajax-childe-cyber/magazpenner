#include "Sellings.hpp"

size_t checkSize = 0;
size_t* idArrCheck = nullptr;
std::wstring* nameArrCheck = nullptr;
size_t* countArrCheck;
double* priceArrCheck = nullptr;
double* totalPriceArrCheck = nullptr;

double cashIncome = 0.0;
double nonCashIncome = 0.0;
double cashBox = rand() % 5000 + 10000;
int discountRate = 0;
std::wstring discountName;

void Selling()
{
	std::wstring chooseId, chooseCount, choose, chooseMoney;
	size_t count;
	int id = 0, cardChance = 0, chance = 0, SleepTimer = 0;
	bool isSellingBegin = false;
	double totalSum = 0, fullSum = 0;
	double money = 0;


	while (true)
	{
		ShopStorage();
		std::wcout << L"Введите ID товара для покупки или  \"exit\" для завершения покупок: ";
		Getline(chooseId);

		if ((chooseId == L"exit" || chooseId == L"Exit") && !isSellingBegin)
		{
			std::wcout << L"Выход без покупок";
			Sleep(1500);
			return;
		}
		else if (chooseId == L"exit" || chooseId == L"Exit")
		{
			totalSum = ApplyDiscount(fullSum);
			system("cls");
			PrintCheck(totalSum);
			std::wcout << L"Подтвердить покупку?\n1 - Да\n2 - Добавить ещё товары\n3 - отмена покупки\n\n";
			Getline(choose);
			if (choose == L"1")
			{
				int shoeId = -1;
				for (size_t i = 0; i < sizeSt; i++)
				{
					if (nameArr[i] == L"Бахилы")
					{
						shoeId = i;
						break;
					}
				}

				if (shoeId >= 0 && countArr[shoeId] > 0)
				{
					bool hasShoe = false;
					for (size_t i = 0; i < checkSize; i++)
					{
						if (idArrCheck[i] == idArr[shoeId])
						{
							hasShoe = true;
							break;
						}
					}

					if (!hasShoe)
					{
						double shoePrice = priceArr[shoeId];
						while (true)
						{
							system("cls");
							std::wcout << L"В чеке нет бахил. Добавить пару за " << shoePrice
								<< L" руб.?\n1 - Да\n2 - Нет\n\nВвод: ";
							Getline(choose);
							if (choose == L"1")
							{
								break;
							}
							else if (choose == L"2")
							{
								shoePrice *= 2;
								std::wcout << L"Какой ещё нет?? Напрудить мне тут решили?!?! иш, вот тебе бахилы по двойной цене!\n";
								Sleep(1500);
								break;
							}
							else
							{
								Err();
							}
						}

						ArrPushBack(idArrCheck, checkSize);
						ArrPushBack(nameArrCheck, checkSize);
						ArrPushBack(countArrCheck, checkSize);
						ArrPushBack(priceArrCheck, checkSize);
						ArrPushBack(totalPriceArrCheck, checkSize);

						checkSize++;

						idArrCheck[checkSize - 1] = idArr[shoeId];
						nameArrCheck[checkSize - 1] = nameArr[shoeId];
						countArrCheck[checkSize - 1] = 1;
						priceArrCheck[checkSize - 1] = shoePrice;
						totalPriceArrCheck[checkSize - 1] = shoePrice;
						countArr[shoeId] -= 1;
						fullSum += shoePrice;
					}
				}
				totalSum = ApplyDiscount(fullSum);
				while (true)
				{
					system("cls");
					PrintCheck(totalSum);
					std::wcout << L"Выберете способ оплаты\n1 - нал\n2 - безнал\n\nВвод: ";
					Getline(choose);
					if (choose == L"1")
					{
						std::wcout << L"Введите кол-во нала: ";
						Getline(chooseMoney);
						if (IsNumber(chooseMoney))
						{
							money = std::stod(chooseMoney);
							if (money < totalSum)
							{;
							std::wcout << L"Недостаточно средств";
									Sleep(1000);
							}
							else if(money - totalSum > cashBox)
							{
								std::wcout << L"НЕт возможности выдать сдачу\n";
									Sleep(1000);

							}
							else
							{
								std::wcout << L"Принято " << money << "\n";
								Sleep(400);
								std::wcout << L"Оплата прошла успешно. Сдача " << money - totalSum << L"рублей\n";
								system("pause");
								cashBox += totalSum;
								cashIncome += totalSum;
								awardArr[currentId] += totalSum;
								for (size_t i = 0; i < checkSize; i++)
								{
									currentStorageSize -= countArrCheck[i];
								}
								CheckArrDeleter();
								return;
							}
						}

					}
					else if (choose == L"2")
					{
						cardChance = rand() % 100 + 1;
						chance = rand() % 50 + 1;
						SleepTimer = 150;
						std::wcout << L"Приложите карту\n";
						system("pause");

						if (cardChance <= chance)
						{
							for (size_t i = 5; i > 0; i--)
							{
								Beep(i * 100, 500);
								std::wcout << i << L" ";
								Sleep(SleepTimer);
								SleepTimer -= 30;
							}
							std::wcout << L"\n\nСоединение не устоновлено, попробуйте снова\n\n";
							Sleep(1300);
						}
						else
						{
							for (size_t i = 5; i > 0; i--)
							{
								Beep(500, 500);
								std::wcout << i << L" ";
								Sleep(SleepTimer);
								SleepTimer -= 30;
							}
							std::wcout << L"\n\nУспешная оплата\n\n";
							Sleep(1300);
							nonCashIncome += totalSum;
							awardArr[currentId] += totalSum;
							for (size_t i = 0; i < checkSize; i++)
							{
								currentStorageSize -= countArrCheck[i];
							}
							CheckArrDeleter();
							return;
						}
					}
					else if (choose == L"3")
					{
						break;
					}
					else if ((choose == L"Imba" || choose == L"imba") && (currentStatus == L"SuperAdmin" || currentStatus == L"Admin"))
					{
						std::wcout << L"Чек оплачен\n";
						Sleep(500);
						for (size_t i = 0; i < checkSize; i++)
						{
							currentStorageSize -= countArrCheck[i];
						}
						CheckArrDeleter();
						return;
					}
					else
					{

					}
				}
			}
			else if (choose == L"2")
			{
				continue;
			}
			else if (choose == L"3")
			{
				for (size_t i = 0; i < checkSize; i++)
				{
					countArr[idArrCheck[i] - 1] += countArrCheck[i];
				}
				CheckArrDeleter();
				std::wcout << L"Отмена покупки\n";
				Sleep(500);
				return;
			}
			else
			{
				Err();
			}

		}
		else if (IsNumber(chooseId))
		{
			id = std::stoi(chooseId) - 1;
			if (id < 0 || id > sizeSt - 1)
			{
				Err();
			}
			else
			{
				std::wcout << L"Введите кол-во товара для покупки или \"0\" для выбора другого товара: ";
				Getline(chooseCount);
				if (chooseCount == L"0")
				{
					std::wcout << L"Отмена\n";
					Sleep(1000);
				}
				else if (IsNumber(chooseCount))
				{
					count = std::stoull(chooseCount);
					if (count < 1 || count > countArr[id])
					{
						std::wcout << "Ошибка кол-ва. Осталось на складе " << countArr[id]
							<< L"\n";
						Sleep(1000);
					}
					else
					{
						int checkId = IsNotSame(id, idArrCheck, checkSize);
						if (checkId < 0)
						{
							ArrPushBack(idArrCheck, checkSize);
							ArrPushBack(nameArrCheck, checkSize);
							ArrPushBack(countArrCheck, checkSize);
							ArrPushBack(priceArrCheck, checkSize);
							ArrPushBack(totalPriceArrCheck, checkSize);

							checkSize++;

							idArrCheck[checkSize - 1] = idArr[id];
							nameArrCheck[checkSize - 1] = nameArr[id];
							countArrCheck[checkSize - 1] = count;
							priceArrCheck[checkSize - 1] = priceArr[id];
							totalPriceArrCheck[checkSize - 1] = priceArr[id] * count;
							countArr[id] -= count;
							fullSum += priceArr[id] * count;
						}
						else
						{
							countArrCheck[checkId] += count;
							totalPriceArrCheck[checkId] += count * priceArr[id];
							countArr[id] -= count;
							fullSum += count * priceArr[id];
						}
						std::wcout << L"Товар  добавлен в чек\n";
						Sleep(500);
						if (!isSellingBegin)
						{
							isSellingBegin = true;
						}
					}
				}
			}
		}
	}
}

void PrintCheck(const double& totalSum)
{
	std::wcout << L"№   ID\t " << std::left << std::setw(40) << L"Название товара\t\t"
		<< L" Цена за ед\t" << L"Кол-во\t\t" << L"Итого\n\n";

	for (size_t i = 0; i < checkSize; i++)
	{
		std::wcout << i + 1 << L"  " << idArrCheck[i] << L"\t" << std::left << std::setw(40)
			<< nameArrCheck[i] << L"\t" << std::fixed << std::setprecision(2)
			<< priceArrCheck[i] << L"\t\t" << countArrCheck[i] << L"\t\t"
			<< totalPriceArrCheck[i] << L"\n";
	}
	if (discountRate > 0)
	{
		std::wcout << L"\n" << discountName << L": " << discountRate << L"%\n";
	}
	std::wcout << L"К оплате: " << totalSum << L"\n\n";
}

void CheckArrDeleter()
{
	delete[]idArrCheck;
	delete[]nameArrCheck;
	delete[]countArrCheck;
	delete[]priceArrCheck;
	delete[]totalPriceArrCheck;

	idArrCheck = nullptr;
	nameArrCheck = nullptr;
	countArrCheck = nullptr;
	priceArrCheck = nullptr;
	totalPriceArrCheck = nullptr;

	checkSize = 0;
}

void ShowIncome()
{
	system("cls");
	std::wcout << L"Наличных в кассе " << cashBox << L"\n";
	std::wcout << L"Доход за наличные " << cashIncome << L"\n";
	std::wcout << L"Доход по безналу " << nonCashIncome << L"\n\n";
	std::wcout << L"Ваши продажи " << awardArr[currentId] << L"\n";
	std::wcout << L"Ваши премии " << awardArr[currentId] * 0.01 << L"\n";
	std::wcout << L"Ваши штрафы " << fineArr[currentId] << L"\n\n";
	std::wcout << L"Общий доход за смену " << cashIncome + nonCashIncome << L"\n";
	system("pause");
}

int VolumeDiscount(double sum)
{
	if (sum >= 5000)
	{
		return 5;
	}
	else
	{
		return 0;
	}
}

int CountDiscount()
{

	size_t maxCount = 0;

	for (size_t i = 0; i < checkSize; i++)
	{
		if (countArrCheck[i] > maxCount)
		{
			maxCount = countArrCheck[i];
		}
	}

	if (maxCount > 10)
	{
		maxCount = 10;
	}

	return maxCount;
}

double ApplyDiscount(double sum)
{
	int a = VolumeDiscount(sum);
	int b = CountDiscount();

	discountRate = a + b;

	if (a > 0 && b > 0)
	{
		discountName = L"Скидка за объём + скидка за количество";
	}
	else if (a > 0)
	{
		discountName = L"Скидка за объём";
	}
	else if (b > 0)
	{
		discountName = L"Скидка за количество";
	}
	else
	{
		discountName = L"";
	}

	return sum * (100 - discountRate) / 100;
}