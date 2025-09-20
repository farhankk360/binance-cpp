#include <iostream>
#include "Wallet.h"
#include "CSVReader.h"

using namespace std;

Wallet::Wallet() {}

void Wallet::insertCurrency(const string currency, double amount)
{
  if (amount < 0)
  {
    throw std::invalid_argument("Amount cannot be negative");
  }

  currencies[currency] += amount; // Directly update the map
}

bool Wallet::containsCurrency(const string currency, double amount)
{
  return currencies.count(currency) && currencies[currency] >= amount;
}

string Wallet::toString()
{
  if (currencies.empty())
    return "Wallet is empty";

  string result = "Wallet Contents:\n";
  for (const auto &pair : currencies)
  {
    result += "- " + pair.first + ": " + to_string(pair.second) + "\n";
  }
  return result;
}

bool Wallet::removeCurrency(const string currency, double amount)
{
  if (amount < 0)
  {
    throw std::invalid_argument("Amount cannot be negative");
  }

  if (!containsCurrency(currency, amount))
  {
    return false; // Not enough currency
  }

  currencies[currency] -= amount;

  // If balance goes to zero, remove the currency entry
  if (currencies[currency] == 0)
  {
    currencies.erase(currency);
  }

  return true;
}

bool Wallet::canFulfillOrder(const OrderBookEntry &order)
{
  vector<string> pair = CSVReader::tokenizer(order.product, '/');

  if (order.type == OrderBookType::ASK)
  {
    return containsCurrency(pair[0], order.amount);
  }

  if (order.type == OrderBookType::BID)
  {
    return containsCurrency(pair[1], order.price * order.amount);
  }

  return false;
}

void Wallet::processSale(const OrderBookEntry &sale)
{
  vector<string> pair = CSVReader::tokenizer(sale.product, '/');

  if (sale.type == OrderBookType::ASK_SALE)
  {
    insertCurrency(pair[1], sale.price * sale.amount);
    removeCurrency(pair[0], sale.amount);
  }
  else if (sale.type == OrderBookType::BID_SALE)
  {
    insertCurrency(pair[0], sale.amount);
    removeCurrency(pair[1], sale.price * sale.amount);
  }
}
