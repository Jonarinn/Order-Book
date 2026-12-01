#include "../include/lob/types.hpp"

#include <iostream>
#include <stdio.h>
using namespace std;

struct Order {
  OrderId id;
  Price price;
  Quantity quantity;
  Side side;
};

int order_book_setup() {
  int age;

  cout << "Type your age: ";

  if (!(cin >> age)) {
    cerr << "Invalid input";
    return 1;
  }

  cout << "Age: " << age << "\n";
  return 0;
};