#pragma once
#include <vector>
#include "OrderBook.h"
#include "Wallet.h"

class BinanceMain
{
public:
  BinanceMain();
  /** Call this to start the sim */
  void init();

private:
  void printMenu();
  int getUserOption();
  void printHelp();
  void printMarketStats();
  void enterAsk();
  void enterBid();
  void printWallet();
  void gotoNextTimeframe();
  void printMarket();
  void printBadInput();
  void processUserOption(int userOption);

  string currentTime;

  OrderBook orderBook{"20200317.csv"};

  Wallet wallet;

  // string getPreviousTimeframe(const string& currentTime);
  void processUserOrderInput(const string &userInput, const OrderBookType &type);
};