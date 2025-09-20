#include <string>
#include <map>
#include "OrderBook.h"
#include "CSVReader.h"
#include <algorithm>

using namespace std;

OrderBook::OrderBook(string filename)
{
    CSVReader reader;
    orders = reader.readCSV(filename);
}

vector<string> OrderBook::getKnownProducts()
{
    vector<string> products;
    map<string, bool> prodMap;

    for (const OrderBookEntry &obe : orders)
    {
        prodMap[obe.product] = true;
    }

    for (auto const &x : prodMap)
    {
        products.push_back(x.first);
    }

    return products;
}

vector<OrderBookEntry> OrderBook::getOrders(const OrderBookType type, const string product, const string timestamp)
{
    vector<OrderBookEntry> filteredOrders;
    for (const OrderBookEntry &order : orders)
    {
        if (order.type == type && order.product == product && order.timestamp == timestamp)
        {
            filteredOrders.push_back(order);
        }
    }
    return filteredOrders;
}

double OrderBook::getHighPrice(vector<OrderBookEntry> &orders)
{
    double highPrice = orders[0].price;
    for (const OrderBookEntry &order : orders)
    {
        if (order.price > highPrice)
        {
            highPrice = order.price;
        }
    }
    return highPrice;
}

double OrderBook::getLowPrice(vector<OrderBookEntry> &orders)
{
    double lowPrice = orders[0].price;
    for (const OrderBookEntry &order : orders)
    {
        if (order.price < lowPrice)
        {
            lowPrice = order.price;
        }
    }
    return lowPrice;
}

double OrderBook::getSpread(const string &product, const string &timestamp)
{
    vector<OrderBookEntry> asks = getOrders(OrderBookType::ASK, product, timestamp);
    vector<OrderBookEntry> bids = getOrders(OrderBookType::BID, product, timestamp);

    double lowestAsk = getLowPrice(asks);
    double highestBid = getHighPrice(bids);

    return highestBid - lowestAsk;
}

string OrderBook::getEarliestTime()
{
    string earliestTime = orders[0].timestamp;
    return earliestTime;
}

string OrderBook::getNextTime(string timestamp)
{
    string nextTimeStamp = "";
    for (const OrderBookEntry &order : orders)
    {
        if (order.timestamp > timestamp)
        {
            nextTimeStamp = order.timestamp;
            break;
        }
    }
    if (nextTimeStamp == "")
    {
        nextTimeStamp = orders[0].timestamp;
    }

    return nextTimeStamp;
}

string OrderBook::getPreviousTime(const string &currentTime)
{
    // Find the current time index
    int currentIndex = -1;
    vector<string> timeframes;

    // Get all unique timestamps
    map<string, bool> timestamps;
    for (const OrderBookEntry &order : orders)
    {
        timestamps[order.timestamp] = true;
    }

    // Convert to vector and sort
    for (const auto &entry : timestamps)
    {
        timeframes.push_back(entry.first);
    }

    // Find current time index
    for (size_t i = 0; i < timeframes.size(); i++)
    {
        if (timeframes[i] == currentTime)
        {
            currentIndex = i;
            break;
        }
    }

    // If we found it and it's not the first timestamp, return the previous one
    if (currentIndex > 0)
    {
        return timeframes[currentIndex - 1];
    }

    return ""; // Return empty string if no previous time
}

double OrderBook::getAveragePrice(vector<OrderBookEntry> &orders)
{
    if (orders.empty())
    {
        return 0.0;
    }

    double sum = 0.0;
    for (const OrderBookEntry &order : orders)
    {
        sum += order.price;
    }

    return sum / orders.size();
}

double OrderBook::getPriceChangePercentage(const string &product,
                                           const string &currentTimestamp,
                                           const string &previousTimestamp)
{
    // Get asks for current and previous timestamps
    vector<OrderBookEntry> currentAsks = getOrders(OrderBookType::ASK, product, currentTimestamp);
    vector<OrderBookEntry> previousAsks = getOrders(OrderBookType::ASK, product, previousTimestamp);

    // If we don't have orders for either period, return 0
    if (currentAsks.empty() || previousAsks.empty())
    {
        return 0.0;
    }

    // Calculate average prices for both periods
    double currentAvgPrice = getAveragePrice(currentAsks);
    double previousAvgPrice = getAveragePrice(previousAsks);

    // Calculate percentage change
    if (previousAvgPrice == 0)
    {
        return 0.0; // Avoid division by zero
    }

    return ((currentAvgPrice - previousAvgPrice) / previousAvgPrice) * 100.0;
}

void OrderBook::insertOrder(const OrderBookEntry &order)
{
    orders.push_back(order);

    // sort the orders by timestamp
    sort(orders.begin(), orders.end(), OrderBookEntry::compareByTimestamp);
}

vector<OrderBookEntry> OrderBook::matchOrders(const string &product, const string &timestamp)
{
    // The pseudocode algorithm for the matching engine
    // Here is the pseudocode algorithm.

    // asks = orderbook.asks in this timeframe
    vector<OrderBookEntry> asks = getOrders(OrderBookType::ASK, product, timestamp);
    // bids = orderbook.bids in this timeframe
    vector<OrderBookEntry> bids = getOrders(OrderBookType::BID, product, timestamp);

    // sales = []
    vector<OrderBookEntry> sales;

    // sort asks lowest first
    sort(asks.begin(), asks.end(), OrderBookEntry::compareByPriceAsc);
    // sort bids highest first
    sort(bids.begin(), bids.end(), OrderBookEntry::compareByPriceDesc);

    // for ask in asks:
    for (OrderBookEntry &ask : asks)
    {
        // for bid in bids:
        for (auto &bid : bids)
        {
            // sale = new orderbookentry()
            OrderBookEntry sale{
                timestamp,
                product,
                OrderBookType::ASK_SALE,
                ask.price,
                0, // amount will be set below
            };

            if (bid.username == "simuser")
            {
                sale.type = OrderBookType::BID_SALE;
                sale.username = "simuser";
            }

            if (ask.username == "simuser")
            {
                sale.type = OrderBookType::ASK_SALE;
                sale.username = "simuser";
            }

            // if bid.price >= ask.price # we have a match
            if (bid.price >= ask.price)
            {
                // if bid.amount == ask.amount: # bid completely clears ask
                if (bid.amount == ask.amount)
                {
                    // sale.amount = ask.amount
                    sale.amount = ask.amount;
                    sales.push_back(sale);
                    bid.amount = 0; // make sure the bid is not processed again
                    break;          // can do no more with this ask, go onto the next ask
                }

                // if bid.amount > ask.amount: # ask is completely gone slice the bid
                if (bid.amount > ask.amount)
                {
                    sale.amount = ask.amount;
                    sales.push_back(sale);
                    bid.amount -= ask.amount; // adjust the bid in place
                    break;                    // ask is completely gone, so go to next ask
                }

                // if bid.amount < ask.amount # bid is completely gone, slice the ask
                if (bid.amount < ask.amount && bid.amount > 0)
                {
                    sale.amount = bid.amount;
                    sales.push_back(sale);
                    ask.amount -= bid.amount; // update the ask
                    bid.amount = 0;           // make sure the bid is not processed again
                    continue;                 // some ask remains so go to the next bid
                }
            }
        }
    }

    return sales;
}