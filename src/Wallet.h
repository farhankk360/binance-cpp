#pragma once
#include <iostream>
#include <map>
#include "OrderBookEntry.h"

using namespace std;

class Wallet
{
public:
  Wallet();
  /**
   * Add a currency to the wallet
   * @param currency The currency to add
   * @param amount The amount of the currency to add
   */
  void insertCurrency(const string currency, double amount);

  /**
   * Check if the wallet contains a currency
   * @param currency The currency to get
   * @param amount The amount of the currency to get
   * @return The amount of the currency
   */
  bool containsCurrency(const string currency, double amount);

  /**
   * Generate a string representation of the wallet
   * @param currency The currency to get
   * @return The amount of the currency
   */
  string toString();

  /**
   * Remove a currency from the wallet
   * @param currency The currency to remove
   * @param amount The amount of the currency to remove
   * @return bool
   */
  bool removeCurrency(const string currency, double amount);

  /**
   * Check if the wallet can fulfill an order
   * @param order The order to check
   * @return bool
   */
  bool canFulfillOrder(const OrderBookEntry &order);

  /**
   * update the contents of the wallet, assumes the order was made by the owner of the wallet
   * @param sale The sale to process
   */
  void processSale(const OrderBookEntry &sale);

private:
  map<string, double> currencies;
};