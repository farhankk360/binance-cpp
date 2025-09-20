#pragma once
#include <vector>
#include "OrderBookEntry.h"

using namespace std;

class CSVReader
{
public:
  CSVReader();
  /** parse the sent CSV file into multiple
   * OrderBookEntry objects which should contain
   * lines like:
   * 2020/03/17 17:01:24.884492,ETH/BTC,bid,0.02187305,6.85567013
   */
  static vector<OrderBookEntry> readCSV(string csvFileName);
  static vector<string> tokenizer(string csvLine, char separator);
  static OrderBookEntry stringsToOBE(
      string _timestamp,
      string _product,
      OrderBookType _type,
      string _price,
      string _amount);

private:
  static OrderBookEntry stringsToOBE(const vector<string> &tokens);
};