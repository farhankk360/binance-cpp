#include "OrderBookEntry.h"
#include <stdexcept>

using namespace std;

OrderBookEntry::OrderBookEntry(
    string _timestamp,
    string _product,
    OrderBookType _type,
    double _price,
    double _amount,
    string _username) : timestamp(_timestamp), product(_product), type(_type), price(_price), amount(_amount), username(_username)
{
}

OrderBookType OrderBookEntry::stringToOrderBookType(string s)
{
    if (s == "bid")
        return OrderBookType::BID;
    if (s == "ask")
        return OrderBookType::ASK;
    if (s == "bid_sale")
        return OrderBookType::BID_SALE;
    if (s == "ask_sale")
        return OrderBookType::ASK_SALE;

    throw invalid_argument("Unknown OrderBookType: " + s);
}

bool OrderBookEntry::compareByTimestamp(const OrderBookEntry &a, const OrderBookEntry &b)
{
    return a.timestamp < b.timestamp;
}

bool OrderBookEntry::compareByPriceAsc(const OrderBookEntry &a, const OrderBookEntry &b)
{
    return a.price < b.price;
}

bool OrderBookEntry::compareByPriceDesc(const OrderBookEntry &a, const OrderBookEntry &b)
{
    return a.price > b.price;
}