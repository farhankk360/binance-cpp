#pragma once
#include "OrderBookEntry.h"
#include "CSVReader.h"
#include <vector>
#include <string>

using namespace std;

class OrderBook
{
public:
  /**
   * construct, Load the order book from a CSV file
   */
  OrderBook(string filename);
  /**
   * Get a list of known products in the dataset
   * @return A vector of strings, each string is a product
   */
  vector<string> getKnownProducts();
  /**
   * Get a list of known products
   * @param product The product to filter by
   * @param type The type of order to filter by
   * @param timestamp The timestamp to filter by
   * @return A vector of OrderBookEntry objects
   */
  vector<OrderBookEntry> getOrders(OrderBookType type, string product, string timestamp);

  /**
   * Get the highest price for a product
   * @param orders A vector of OrderBookEntry objects
   * @return The highest price
   */
  static double getHighPrice(vector<OrderBookEntry> &orders);

  /**
   * Get the lowest price for a product
   * @param orders A vector of OrderBookEntry objects
   * @return The lowest price
   */
  static double getLowPrice(vector<OrderBookEntry> &orders);

  /**
   * Get the spread for orders
   * @param product The product to filter by
   * @param timestamp The timestamp to filter by
   * @return The spread
   */
  double getSpread(const string &product, const string &timestamp);

  /**
   * Get the earliest time in the order book
   * @return The earliest time
   */
  string getEarliestTime();

  /**
   * Get the next time after the sent time in the order book,
   * if the sent time is the last time, return the first time
   * @param timestamp The time to start from
   * @return The next time
   */
  string getNextTime(string timestamp);

  /**
   * Get the time before the sent time in the order book,
   * if the sent time is the first time, return an empty string
   * @param currentTime The time to start from
   * @return The previous time
   */
  string getPreviousTime(const string &currentTime);

  /**
   * Calculate the percentage change in price between two timestamps
   * @param product The product to calculate for
   * @param currentTimestamp The current timestamp
   * @param previousTimestamp The previous timestamp to compare with
   * @return The percentage change (positive for increase, negative for decrease)
   */
  double getPriceChangePercentage(const string &product, const string &currentTimestamp, const string &previousTimestamp);

  /**
   * Calculate the average (mean) price for a set of orders
   * @param orders A vector of OrderBookEntry objects
   * @return The average price
   */
  static double getAveragePrice(vector<OrderBookEntry> &orders);

  /**
   * Get the total amount for a set of orders
   * @param orders A vector of OrderBookEntry objects
   * @return The total amount
   */
  void insertOrder(const OrderBookEntry &order);

  /**
   * Match asks to bids for a given product and timestamp
   * @param product The product to match
   * @param timestamp The timestamp to match
   * @return A vector of matched OrderBookEntry objects
   */
  vector<OrderBookEntry> matchOrders(const string &product, const string &timestamp);

private:
  vector<OrderBookEntry> orders;
};