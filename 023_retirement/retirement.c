#include <stdio.h>
#include <stdlib.h>

struct _retire_info {
  int months;
  double contribution;
  double rate_of_return;
};
typedef struct _retire_info retire_info;

double calculate_money(int age, double money, retire_info info) {
  int years = age / 12;
  int months = age % 12;
  printf("Age %3d month %2d you have $%.2f\n", years, months, money);
  double new_money = money + money * info.rate_of_return + info.contribution;
  return new_money;
}

void retirement(int startAge, double initial, retire_info working, retire_info retired) {
  double money = initial;
  for (int i = startAge; i < startAge + working.months; i++) {
    money = calculate_money(i, money, working);
  }
  for (int i = startAge + working.months; i < startAge + working.months + retired.months;
       i++) {
    money = calculate_money(i, money, retired);
  }
}

int main(void) {
  retire_info working = {489, 1000, 0.045 / 12};
  retire_info retired = {384, -4000, 0.01 / 12};
  retirement(327, 21345, working, retired);
  return 0;
}
