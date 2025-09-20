#pragma once
#include <string>

using namespace std;

enum class OrderBookType
{
  BID,
  ASK,
  BID_SALE,
  ASK_SALE
};

class OrderBookEntry
{
public:
  OrderBookEntry(
      string _timestamp,
      string _product,
      OrderBookType _type,
      double _price,
      double _amount,
      string _username = "dataset");

  static OrderBookType stringToOrderBookType(string s);
  static bool compareByTimestamp(const OrderBookEntry &a, const OrderBookEntry &b);
  static bool compareByPriceAsc(const OrderBookEntry &a, const OrderBookEntry &b);
  static bool compareByPriceDesc(const OrderBookEntry &a, const OrderBookEntry &b);

  string timestamp;
  string product;
  OrderBookType type;
  double price;
  double amount;
  string username;
};