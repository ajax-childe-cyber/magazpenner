#ifndef _SELLINGS_HPP
#define	_SELLINGS_HPP
#include "Stroge.hpp"

extern size_t checkSize;
extern size_t* idArrCheck;
extern std::wstring* nameArrCheck;
extern size_t* countArrCheck;
extern double* priceArrCheck;
extern double* totalPriceArrCheck;

extern double cashIncome;
extern double nonCashIncome;
extern double cashBox;

void Selling();
void PrintCheck(const double& totalSum);
void CheckArrDeleter();
void ShowIncome();
int VolumeDiscount(double sum);
int CountDiscount();
double ApplyDiscount(double sum);




#endif //!_SELLINGS_HPP