#include <iostream>
#include "CSVReader.h"
#include "OrderBookEntry.h"
#include <fstream>

using namespace std;

CSVReader::CSVReader() {}

vector<string> CSVReader::tokenizer(string csvLine, char separator)
{
  vector<string> tokens;
  signed int start, end = 0;
  string token;

  do
  {
    start = csvLine.find_first_not_of(separator, end);
    if (start == string::npos)
      break;
    end = csvLine.find(separator, start);

    token = csvLine.substr(start, end - start);

    token.erase(0, token.find_first_not_of(' ')); // Trim left
    token.erase(token.find_last_not_of(' ') + 1); // Trim right

    tokens.push_back(token);
  } while (end != string::npos);

  return tokens;
}

vector<OrderBookEntry> CSVReader::readCSV(string csvFileName)
{
  vector<OrderBookEntry> orders;
  ifstream csvFile{csvFileName};

  if (!csvFile.is_open())
  {
    cout << "Error opening file" << endl;
    return orders;
  }
  else
  {
    cout << "File opened successfully" << endl;

    string line;
    while (getline(csvFile, line))
    {
      vector<string> tokens = tokenizer(line, ',');

      if (tokens.size() != 5)
      {
        cout << "Bad line: " << line << endl;
        throw exception{};
      }

      try
      {
        orders.push_back(stringsToOBE(tokens));
      }
      catch (const exception &e)
      {
        cout << "Bad float: " << tokens[3] << endl;
        cout << "Bad float: " << tokens[4] << endl;
        throw;
      }
    }
    csvFile.close();
  }

  return orders;
}

OrderBookEntry CSVReader::stringsToOBE(const vector<string> &tokens)
{
  OrderBookEntry order{
      tokens[0],
      tokens[1],
      OrderBookEntry::stringToOrderBookType(tokens[2]),
      stod(tokens[3]),
      stod(tokens[4])};
  return order;
}

OrderBookEntry CSVReader::stringsToOBE(
    string _timestamp,
    string _product,
    OrderBookType _type,
    string _price,
    string _amount)
{

  double price, amount;
  try
  {
    price = stod(_price);
    amount = stod(_amount);
  }
  catch (const exception &e)
  {
    cout << "Bad float: " << _price << endl;
    cout << "Bad float: " << _amount << endl;
    throw;
  }

  OrderBookEntry order{
      _timestamp,
      _product,
      _type,
      price,
      amount};
  return order;
}
