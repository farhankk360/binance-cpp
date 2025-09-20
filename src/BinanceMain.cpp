#include <iostream>
#include <map>
#include <string>
#include <vector>
#include <iomanip>
#include "BinanceMain.h"
#include "OrderBookEntry.h"
#include "CSVReader.h"

using namespace std;

BinanceMain::BinanceMain()
{
}

void BinanceMain::init()
{
  int input;
  currentTime = orderBook.getEarliestTime();

  wallet.insertCurrency("BTC", 10.0);

  while (true)
  {
    // map<int, void (*)()> menu;
    // menu[1] = printHelp;
    printMenu();

    input = getUserOption();
    processUserOption(input);
  }
}

void BinanceMain::printMenu()
{
  cout << endl;

  cout << "--------------" << endl;
  cout << " Welcome to   " << endl;
  cout << " BINANCE++   " << endl;
  cout << "--------------" << endl;

  cout << endl;

  // print help
  cout << "1: Print help " << endl;
  // print exchange stats
  cout << "2: Print exchange stats " << endl;
  // print make an ask
  cout << "3: Make an Ask " << endl;
  // make bid
  cout << "4: Make a bid " << endl;
  // print wallet
  cout << "5: Print wallet " << endl;
  // continue
  cout << "6: Continue " << endl;

  cout << "============" << endl;
  cout << "Current Time is: " << currentTime << endl;

  cout << "Type in 1-6 " << endl;

  cout << endl;
}

int BinanceMain::getUserOption()
{
  int userOption;
  cin >> userOption;

  cout << "You selected: " << userOption << endl;

  // clear the error flag
  cin.clear();
  // discard the buffer
  cin.ignore();

  return userOption;
}

void BinanceMain::processUserOrderInput(const string &userInput, const OrderBookType &type)
{
  // Parse the user input
  vector<string> tokens = CSVReader::tokenizer(userInput, ',');

  if (tokens.size() != 3)
  {
    cout << "Invalid input format. Please enter in the format: product,price,amount" << endl;
    return;
  }

  try
  {
    OrderBookEntry obe = CSVReader::stringsToOBE(
        currentTime,
        tokens[0],
        type,
        tokens[1],
        tokens[2]);

    obe.username = "simuser";

    if (wallet.canFulfillOrder(obe))
    {
      // Insert the order into the order book
      orderBook.insertOrder(obe);
      cout << "Order inserted" << endl;
    }
    else
    {
      cout << "Insufficient funds in wallet to fulfill order." << endl;
      return;
    }
  }
  catch (const exception &e)
  {
    cout << "Error parsing input: " << e.what() << endl;
    return;
  }
}

void BinanceMain::printHelp()
{
  cout << "Help - your aim is to make money. Analyse the market and make bids and offers" << endl;
}

void BinanceMain::printMarketStats()
{
  cout << "Market Stats: " << endl;

  for (const string &product : orderBook.getKnownProducts())
  {
    cout << "Product: " << product << endl;

    // Get ASK orders
    vector<OrderBookEntry> entries = orderBook.getOrders(OrderBookType::ASK, product, currentTime);
    cout << "ASKS: " << entries.size() << endl;

    if (!entries.empty())
    {
      cout << "Max ask: " << OrderBook::getHighPrice(entries) << endl;
      cout << "Min ask: " << OrderBook::getLowPrice(entries) << endl;
      cout << "Avg ask: " << OrderBook::getAveragePrice(entries) << endl;
    }

    // Get BID orders
    entries = orderBook.getOrders(OrderBookType::BID, product, currentTime);
    cout << "BIDS: " << entries.size() << endl;

    if (!entries.empty())
    {
      cout << "Max bid: " << OrderBook::getHighPrice(entries) << endl;
      cout << "Min bid: " << OrderBook::getLowPrice(entries) << endl;
      cout << "Avg bid: " << OrderBook::getAveragePrice(entries) << endl;
    }

    // Get previous time for calculating 24h change
    string previousTime = orderBook.getPreviousTime(currentTime);
    if (!previousTime.empty())
    {
      double changePercentage = orderBook.getPriceChangePercentage(product, currentTime, previousTime);
      cout << "24h Change: " << fixed << setprecision(2) << changePercentage << "%" << endl;

      // Display with color formatting like in Binance (green for positive, red for negative)
      if (changePercentage > 0)
      {
        cout << "Price trend: \033[32m↑ RISING\033[0m" << endl; // Green text
      }
      else if (changePercentage < 0)
      {
        cout << "Price trend: \033[31m↓ FALLING\033[0m" << endl; // Red text
      }
      else
      {
        cout << "Price trend: STABLE" << endl;
      }
    }

    cout << "-------------------" << endl;
  }
}

void BinanceMain::enterAsk()
{
  cout << "Make an ask: Enter amount: product,price,amount, eg. ETH/BTC,200,0.5 " << endl;
  string userInput = "";

  getline(cin, userInput);
  cout << "You entered: " << userInput << endl;

  processUserOrderInput(userInput, OrderBookType::ASK);
}

void BinanceMain::enterBid()
{
  cout << "Make a bid: Enter amount, Enter amount: product,price,amount, eg. BTC/USDT,200,0.01 " << endl;
  string userInput = "";

  getline(cin, userInput);
  cout << "You entered: " << userInput << endl;
  processUserOrderInput(userInput, OrderBookType::BID);
}

void BinanceMain::printWallet()
{
  cout << wallet.toString() << endl;
}

void BinanceMain::gotoNextTimeframe()
{
  cout << "Going to next timeframe" << endl;
  for(string product : orderBook.getKnownProducts()) {
    cout << "Matching: " << product << endl;
    vector<OrderBookEntry> sales = orderBook.matchOrders(product, currentTime);
    cout << "Matched: " << sales.size() << endl;
    for (const OrderBookEntry &sale : sales)
    {
      cout << "Sale: " << sale.product << " " << sale.price << " " << sale.amount << endl;
      
      if(sale.username == "simuser") {
        wallet.processSale(sale);
        cout << "Sale processed: " << sale.product << " " << sale.price << " " << sale.amount << endl;
      }
    }
  }

  cout << "Wallet: " << wallet.toString() << endl;

  currentTime = orderBook.getNextTime(currentTime);
  cout << "Current time is now: " << currentTime << endl;
}

void BinanceMain::printMarket()
{
  cout << "Market: BTC/USD" << endl;
}

void BinanceMain::printBadInput()
{
  cout << "Invalid option. Choose 1-6 " << endl;
}

void BinanceMain::processUserOption(int userOption)
{
  if (userOption == 1)
  {
    printHelp();
  }
  else if (userOption == 2)
  {
    printMarketStats();
  }
  else if (userOption == 3)
  {
    enterAsk();
  }
  else if (userOption == 4)
  {
    enterBid();
  }
  else if (userOption == 5)
  {
    printWallet();
  }
  else if (userOption == 6)
  {
    gotoNextTimeframe();
  }
  else
  {
    printBadInput();
  }
}
