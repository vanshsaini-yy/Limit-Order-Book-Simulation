#include <gtest/gtest.h>
#include "engine/matching_engine.hpp"
#include "support/new_order.hpp"

class MatchingEngineCancelIncomingSTPTest : public ::testing::Test {
protected:
    LimitOrderBook orderBook;
    CancelIncomingSTP cancelIncomingPolicy;
    MatchingEngine engine{&orderBook, &cancelIncomingPolicy};
};

// =====================================================================
// Same-owner orders that are not a self-trade
// =====================================================================

TEST_F(MatchingEngineCancelIncomingSTPTest, Submit_SameOwnerBuyAtSamePriceAsRestingBuy_BothStayPending) {
    OwnerID sameOwnerID = 1;
    OrderID restingSelfID = 1;
    OrderID incomingSelfID = 2;
    NewOrderRequest restingSelfRequest = newOrderRequestHelper(restingSelfID, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1000);
    NewOrderRequest incomingSelfRequest = newOrderRequestHelper(incomingSelfID, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1001);
    OrderPtr restingSelf = engine.submit(restingSelfRequest).order;

    SubmitResult result = engine.submit(incomingSelfRequest);

    EXPECT_EQ(result.reason, RejectionReason::None);
    EXPECT_EQ(restingSelf->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(restingSelf->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(restingSelfID));
    EXPECT_EQ(result.order->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(result.order->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(incomingSelfID));
}

TEST_F(MatchingEngineCancelIncomingSTPTest, Submit_SameOwnerSellAtSamePriceAsRestingSell_BothStayPending) {
    OwnerID sameOwnerID = 1;
    OrderID restingSelfID = 1;
    OrderID incomingSelfID = 2;
    NewOrderRequest restingSelfRequest = newOrderRequestHelper(restingSelfID, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1000);
    NewOrderRequest incomingSelfRequest = newOrderRequestHelper(incomingSelfID, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1001);
    OrderPtr restingSelf = engine.submit(restingSelfRequest).order;

    SubmitResult result = engine.submit(incomingSelfRequest);

    EXPECT_EQ(result.reason, RejectionReason::None);
    EXPECT_EQ(restingSelf->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(restingSelf->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(restingSelfID));
    EXPECT_EQ(result.order->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(result.order->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(incomingSelfID));
}

TEST_F(MatchingEngineCancelIncomingSTPTest, Submit_SameOwnerBuyAtDifferentPriceFromRestingBuy_BothStayPending) {
    OwnerID sameOwnerID = 1;
    OrderID restingSelfID = 1;
    OrderID incomingSelfID = 2;
    NewOrderRequest restingSelfRequest = newOrderRequestHelper(restingSelfID, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1000);
    NewOrderRequest incomingSelfRequest = newOrderRequestHelper(incomingSelfID, sameOwnerID, 101, 10, Side::Buy, OrderType::Limit, 1001);
    OrderPtr restingSelf = engine.submit(restingSelfRequest).order;

    SubmitResult result = engine.submit(incomingSelfRequest);

    EXPECT_EQ(result.reason, RejectionReason::None);
    EXPECT_EQ(restingSelf->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(restingSelf->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(restingSelfID));
    EXPECT_EQ(result.order->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(result.order->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(incomingSelfID));
}

TEST_F(MatchingEngineCancelIncomingSTPTest, Submit_SameOwnerSellAtDifferentPriceFromRestingSell_BothStayPending) {
    OwnerID sameOwnerID = 1;
    OrderID restingSelfID = 1;
    OrderID incomingSelfID = 2;
    NewOrderRequest restingSelfRequest = newOrderRequestHelper(restingSelfID, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1000);
    NewOrderRequest incomingSelfRequest = newOrderRequestHelper(incomingSelfID, sameOwnerID, 99, 10, Side::Sell, OrderType::Limit, 1001);
    OrderPtr restingSelf = engine.submit(restingSelfRequest).order;

    SubmitResult result = engine.submit(incomingSelfRequest);

    EXPECT_EQ(result.reason, RejectionReason::None);
    EXPECT_EQ(restingSelf->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(restingSelf->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(restingSelfID));
    EXPECT_EQ(result.order->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(result.order->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(incomingSelfID));
}

TEST_F(MatchingEngineCancelIncomingSTPTest, Submit_SameOwnerBuyBelowRestingSell_BothStayPending) {
    OwnerID sameOwnerID = 1;
    OrderID restingSelfSellID = 1;
    OrderID incomingSelfBuyID = 2;
    NewOrderRequest restingSelfSellRequest = newOrderRequestHelper(restingSelfSellID, sameOwnerID, 101, 10, Side::Sell, OrderType::Limit, 1000);
    NewOrderRequest incomingSelfBuyRequest = newOrderRequestHelper(incomingSelfBuyID, sameOwnerID, 99, 10, Side::Buy, OrderType::Limit, 1001);
    OrderPtr restingSelfSell = engine.submit(restingSelfSellRequest).order;

    SubmitResult result = engine.submit(incomingSelfBuyRequest);

    EXPECT_EQ(result.reason, RejectionReason::None);
    EXPECT_EQ(restingSelfSell->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(restingSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(restingSelfSellID));
    EXPECT_EQ(result.order->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(result.order->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(incomingSelfBuyID));
}

TEST_F(MatchingEngineCancelIncomingSTPTest, Submit_SameOwnerSellAboveRestingBuy_BothStayPending) {
    OwnerID sameOwnerID = 1;
    OrderID restingSelfBuyID = 1;
    OrderID incomingSelfSellID = 2;
    NewOrderRequest restingSelfBuyRequest = newOrderRequestHelper(restingSelfBuyID, sameOwnerID, 99, 10, Side::Buy, OrderType::Limit, 1000);
    NewOrderRequest incomingSelfSellRequest = newOrderRequestHelper(incomingSelfSellID, sameOwnerID, 101, 10, Side::Sell, OrderType::Limit, 1001);
    OrderPtr restingSelfBuy = engine.submit(restingSelfBuyRequest).order;

    SubmitResult result = engine.submit(incomingSelfSellRequest);

    EXPECT_EQ(result.reason, RejectionReason::None);
    EXPECT_EQ(restingSelfBuy->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(restingSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(restingSelfBuyID));
    EXPECT_EQ(result.order->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(result.order->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(incomingSelfSellID));
}

// =====================================================================
// Limit order self-trade
// =====================================================================

TEST_F(MatchingEngineCancelIncomingSTPTest, Submit_BuyAgainstRestingSelfSell_CancelsIncomingAndKeepsResting) {
    OwnerID sameOwnerID = 1;
    OrderID restingSelfSellID = 1;
    OrderID incomingSelfBuyID = 2;
    NewOrderRequest restingSelfSellRequest = newOrderRequestHelper(restingSelfSellID, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1000);
    NewOrderRequest incomingSelfBuyRequest = newOrderRequestHelper(incomingSelfBuyID, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1001);
    OrderPtr restingSelfSell = engine.submit(restingSelfSellRequest).order;

    SubmitResult result = engine.submit(incomingSelfBuyRequest);

    OrderPtr incomingSelfBuy = result.order;
    EXPECT_EQ(result.reason, RejectionReason::SelfTradePrevention);
    EXPECT_EQ(incomingSelfBuy->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(incomingSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfBuyID));
    EXPECT_EQ(restingSelfSell->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(restingSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(restingSelfSellID));
}

TEST_F(MatchingEngineCancelIncomingSTPTest, Submit_SellAgainstRestingSelfBuy_CancelsIncomingAndKeepsResting) {
    OwnerID sameOwnerID = 1;
    OrderID restingSelfBuyID = 1;
    OrderID incomingSelfSellID = 2;
    NewOrderRequest restingSelfBuyRequest = newOrderRequestHelper(restingSelfBuyID, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1000);
    NewOrderRequest incomingSelfSellRequest = newOrderRequestHelper(incomingSelfSellID, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1001);
    OrderPtr restingSelfBuy = engine.submit(restingSelfBuyRequest).order;

    SubmitResult result = engine.submit(incomingSelfSellRequest);

    OrderPtr incomingSelfSell = result.order;
    EXPECT_EQ(result.reason, RejectionReason::SelfTradePrevention);
    EXPECT_EQ(incomingSelfSell->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(incomingSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfSellID));
    EXPECT_EQ(restingSelfBuy->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(restingSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(restingSelfBuyID));
}

TEST_F(MatchingEngineCancelIncomingSTPTest, Submit_BuyFullyFillsAgainstOtherSellBeforeReachingSelfSell_LeavesSelfSellUntouched) {
    OwnerID sameOwnerID = 1;
    OwnerID otherOwnerID = 2;
    OrderID restingOtherSellID = 1;
    OrderID restingSelfSellID = 2;
    OrderID incomingSelfBuyID = 3;
    NewOrderRequest restingOtherSellRequest = newOrderRequestHelper(restingOtherSellID, otherOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1000);
    NewOrderRequest restingSelfSellRequest = newOrderRequestHelper(restingSelfSellID, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfBuyRequest = newOrderRequestHelper(incomingSelfBuyID, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1002);
    OrderPtr restingOtherSell = engine.submit(restingOtherSellRequest).order;
    OrderPtr restingSelfSell = engine.submit(restingSelfSellRequest).order;

    SubmitResult result = engine.submit(incomingSelfBuyRequest);

    OrderPtr incomingSelfBuy = result.order;
    EXPECT_EQ(result.reason, RejectionReason::None);
    EXPECT_EQ(incomingSelfBuy->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(incomingSelfBuy->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfBuyID));
    EXPECT_EQ(restingOtherSell->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(restingOtherSell->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(restingOtherSellID));
    EXPECT_EQ(restingSelfSell->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(restingSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(restingSelfSellID));
}

TEST_F(MatchingEngineCancelIncomingSTPTest, Submit_SellFullyFillsAgainstOtherBuyBeforeReachingSelfBuy_LeavesSelfBuyUntouched) {
    OwnerID sameOwnerID = 1;
    OwnerID otherOwnerID = 2;
    OrderID restingOtherBuyID = 1;
    OrderID restingSelfBuyID = 2;
    OrderID incomingSelfSellID = 3;
    NewOrderRequest restingOtherBuyRequest = newOrderRequestHelper(restingOtherBuyID, otherOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1000);
    NewOrderRequest restingSelfBuyRequest = newOrderRequestHelper(restingSelfBuyID, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfSellRequest = newOrderRequestHelper(incomingSelfSellID, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1002);
    OrderPtr restingOtherBuy = engine.submit(restingOtherBuyRequest).order;
    OrderPtr restingSelfBuy = engine.submit(restingSelfBuyRequest).order;

    SubmitResult result = engine.submit(incomingSelfSellRequest);

    OrderPtr incomingSelfSell = result.order;
    EXPECT_EQ(result.reason, RejectionReason::None);
    EXPECT_EQ(incomingSelfSell->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(incomingSelfSell->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfSellID));
    EXPECT_EQ(restingOtherBuy->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(restingOtherBuy->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(restingOtherBuyID));
    EXPECT_EQ(restingSelfBuy->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(restingSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(restingSelfBuyID));
}

TEST_F(MatchingEngineCancelIncomingSTPTest, Submit_BuyPartlyFillsAgainstOtherSellThenReachesSelfSell_CancelsIncomingRemainderAndKeepsSelfSellUntouched) {
    OwnerID sameOwnerID = 1;
    OwnerID otherOwnerID = 2;
    OrderID restingOtherSellID = 1;
    OrderID restingSelfSellID = 2;
    OrderID incomingSelfBuyID = 3;
    NewOrderRequest restingOtherSellRequest = newOrderRequestHelper(restingOtherSellID, otherOwnerID, 100, 5, Side::Sell, OrderType::Limit, 1000);
    NewOrderRequest restingSelfSellRequest = newOrderRequestHelper(restingSelfSellID, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfBuyRequest = newOrderRequestHelper(incomingSelfBuyID, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1002);
    OrderPtr restingOtherSell = engine.submit(restingOtherSellRequest).order;
    OrderPtr restingSelfSell = engine.submit(restingSelfSellRequest).order;

    SubmitResult result = engine.submit(incomingSelfBuyRequest);

    OrderPtr incomingSelfBuy = result.order;
    EXPECT_EQ(result.reason, RejectionReason::SelfTradePrevention);
    EXPECT_EQ(incomingSelfBuy->getStatus(), OrderStatus::CancelledAfterPartialExecution);
    EXPECT_EQ(incomingSelfBuy->getQty(), static_cast<Quantity>(5));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfBuyID));
    EXPECT_EQ(restingOtherSell->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(restingOtherSell->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(restingOtherSellID));
    EXPECT_EQ(restingSelfSell->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(restingSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(restingSelfSellID));
}

TEST_F(MatchingEngineCancelIncomingSTPTest, Submit_SellPartlyFillsAgainstOtherBuyThenReachesSelfBuy_CancelsIncomingRemainderAndKeepsSelfBuyUntouched) {
    OwnerID sameOwnerID = 1;
    OwnerID otherOwnerID = 2;
    OrderID restingOtherBuyID = 1;
    OrderID restingSelfBuyID = 2;
    OrderID incomingSelfSellID = 3;
    NewOrderRequest restingOtherBuyRequest = newOrderRequestHelper(restingOtherBuyID, otherOwnerID, 100, 5, Side::Buy, OrderType::Limit, 1000);
    NewOrderRequest restingSelfBuyRequest = newOrderRequestHelper(restingSelfBuyID, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfSellRequest = newOrderRequestHelper(incomingSelfSellID, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1002);
    OrderPtr restingOtherBuy = engine.submit(restingOtherBuyRequest).order;
    OrderPtr restingSelfBuy = engine.submit(restingSelfBuyRequest).order;

    SubmitResult result = engine.submit(incomingSelfSellRequest);

    OrderPtr incomingSelfSell = result.order;
    EXPECT_EQ(result.reason, RejectionReason::SelfTradePrevention);
    EXPECT_EQ(incomingSelfSell->getStatus(), OrderStatus::CancelledAfterPartialExecution);
    EXPECT_EQ(incomingSelfSell->getQty(), static_cast<Quantity>(5));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfSellID));
    EXPECT_EQ(restingOtherBuy->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(restingOtherBuy->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(restingOtherBuyID));
    EXPECT_EQ(restingSelfBuy->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(restingSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(restingSelfBuyID));
}

TEST_F(MatchingEngineCancelIncomingSTPTest, Submit_BuyReachesTwoRestingSelfSells_CancelsOnlyIncoming) {
    OwnerID sameOwnerID = 1;
    OrderID firstRestingSelfSellID = 1;
    OrderID secondRestingSelfSellID = 2;
    OrderID incomingSelfBuyID = 3;
    NewOrderRequest firstRestingSelfSellRequest = newOrderRequestHelper(firstRestingSelfSellID, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1000);
    NewOrderRequest secondRestingSelfSellRequest = newOrderRequestHelper(secondRestingSelfSellID, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfBuyRequest = newOrderRequestHelper(incomingSelfBuyID, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1002);
    OrderPtr firstRestingSelfSell = engine.submit(firstRestingSelfSellRequest).order;
    OrderPtr secondRestingSelfSell = engine.submit(secondRestingSelfSellRequest).order;

    SubmitResult result = engine.submit(incomingSelfBuyRequest);

    OrderPtr incomingSelfBuy = result.order;
    EXPECT_EQ(result.reason, RejectionReason::SelfTradePrevention);
    EXPECT_EQ(incomingSelfBuy->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(incomingSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfBuyID));
    EXPECT_EQ(firstRestingSelfSell->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(firstRestingSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(firstRestingSelfSellID));
    EXPECT_EQ(secondRestingSelfSell->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(secondRestingSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(secondRestingSelfSellID));
}

TEST_F(MatchingEngineCancelIncomingSTPTest, Submit_SellReachesTwoRestingSelfBuys_CancelsOnlyIncoming) {
    OwnerID sameOwnerID = 1;
    OrderID firstRestingSelfBuyID = 1;
    OrderID secondRestingSelfBuyID = 2;
    OrderID incomingSelfSellID = 3;
    NewOrderRequest firstRestingSelfBuyRequest = newOrderRequestHelper(firstRestingSelfBuyID, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1000);
    NewOrderRequest secondRestingSelfBuyRequest = newOrderRequestHelper(secondRestingSelfBuyID, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfSellRequest = newOrderRequestHelper(incomingSelfSellID, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1002);
    OrderPtr firstRestingSelfBuy = engine.submit(firstRestingSelfBuyRequest).order;
    OrderPtr secondRestingSelfBuy = engine.submit(secondRestingSelfBuyRequest).order;

    SubmitResult result = engine.submit(incomingSelfSellRequest);

    OrderPtr incomingSelfSell = result.order;
    EXPECT_EQ(result.reason, RejectionReason::SelfTradePrevention);
    EXPECT_EQ(incomingSelfSell->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(incomingSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfSellID));
    EXPECT_EQ(firstRestingSelfBuy->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(firstRestingSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(firstRestingSelfBuyID));
    EXPECT_EQ(secondRestingSelfBuy->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(secondRestingSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(secondRestingSelfBuyID));
}

TEST_F(MatchingEngineCancelIncomingSTPTest, Submit_BuyReachesSelfSellQueuedBeforeOtherSell_CancelsOnlyIncoming) {
    OwnerID sameOwnerID = 1;
    OwnerID otherOwnerID = 2;
    OrderID restingSelfSellID = 1;
    OrderID restingOtherSellID = 2;
    OrderID incomingSelfBuyID = 3;
    NewOrderRequest restingSelfSellRequest = newOrderRequestHelper(restingSelfSellID, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1000);
    NewOrderRequest restingOtherSellRequest = newOrderRequestHelper(restingOtherSellID, otherOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfBuyRequest = newOrderRequestHelper(incomingSelfBuyID, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1002);
    OrderPtr restingSelfSell = engine.submit(restingSelfSellRequest).order;
    OrderPtr restingOtherSell = engine.submit(restingOtherSellRequest).order;

    SubmitResult result = engine.submit(incomingSelfBuyRequest);

    OrderPtr incomingSelfBuy = result.order;
    EXPECT_EQ(result.reason, RejectionReason::SelfTradePrevention);
    EXPECT_EQ(incomingSelfBuy->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(incomingSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfBuyID));
    EXPECT_EQ(restingSelfSell->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(restingSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(restingSelfSellID));
    EXPECT_EQ(restingOtherSell->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(restingOtherSell->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(restingOtherSellID));
}

TEST_F(MatchingEngineCancelIncomingSTPTest, Submit_SellReachesSelfBuyQueuedBeforeOtherBuy_CancelsOnlyIncoming) {
    OwnerID sameOwnerID = 1;
    OwnerID otherOwnerID = 2;
    OrderID restingSelfBuyID = 1;
    OrderID restingOtherBuyID = 2;
    OrderID incomingSelfSellID = 3;
    NewOrderRequest restingSelfBuyRequest = newOrderRequestHelper(restingSelfBuyID, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1000);
    NewOrderRequest restingOtherBuyRequest = newOrderRequestHelper(restingOtherBuyID, otherOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfSellRequest = newOrderRequestHelper(incomingSelfSellID, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1002);
    OrderPtr restingSelfBuy = engine.submit(restingSelfBuyRequest).order;
    OrderPtr restingOtherBuy = engine.submit(restingOtherBuyRequest).order;

    SubmitResult result = engine.submit(incomingSelfSellRequest);

    OrderPtr incomingSelfSell = result.order;
    EXPECT_EQ(result.reason, RejectionReason::SelfTradePrevention);
    EXPECT_EQ(incomingSelfSell->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(incomingSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfSellID));
    EXPECT_EQ(restingSelfBuy->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(restingSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(restingSelfBuyID));
    EXPECT_EQ(restingOtherBuy->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(restingOtherBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(restingOtherBuyID));
}

// =====================================================================
// Limit order self-trade across price levels
// =====================================================================

TEST_F(MatchingEngineCancelIncomingSTPTest, Submit_BuyReachesSelfSellAtBetterPriceBeforeOtherSell_CancelsOnlyIncoming) {
    OwnerID sameOwnerID = 1;
    OwnerID otherOwnerID = 2;
    OrderID restingSelfSellID = 1;
    OrderID restingOtherSellID = 2;
    OrderID incomingSelfBuyID = 3;
    NewOrderRequest restingSelfSellRequest = newOrderRequestHelper(restingSelfSellID, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1000);
    NewOrderRequest restingOtherSellRequest = newOrderRequestHelper(restingOtherSellID, otherOwnerID, 101, 10, Side::Sell, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfBuyRequest = newOrderRequestHelper(incomingSelfBuyID, sameOwnerID, 101, 10, Side::Buy, OrderType::Limit, 1002);
    OrderPtr restingSelfSell = engine.submit(restingSelfSellRequest).order;
    OrderPtr restingOtherSell = engine.submit(restingOtherSellRequest).order;

    SubmitResult result = engine.submit(incomingSelfBuyRequest);

    OrderPtr incomingSelfBuy = result.order;
    EXPECT_EQ(result.reason, RejectionReason::SelfTradePrevention);
    EXPECT_EQ(incomingSelfBuy->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(incomingSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfBuyID));
    EXPECT_EQ(restingSelfSell->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(restingSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(restingSelfSellID));
    EXPECT_EQ(restingOtherSell->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(restingOtherSell->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(restingOtherSellID));
}

TEST_F(MatchingEngineCancelIncomingSTPTest, Submit_SellReachesSelfBuyAtBetterPriceBeforeOtherBuy_CancelsOnlyIncoming) {
    OwnerID sameOwnerID = 1;
    OwnerID otherOwnerID = 2;
    OrderID restingSelfBuyID = 1;
    OrderID restingOtherBuyID = 2;
    OrderID incomingSelfSellID = 3;
    NewOrderRequest restingSelfBuyRequest = newOrderRequestHelper(restingSelfBuyID, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1000);
    NewOrderRequest restingOtherBuyRequest = newOrderRequestHelper(restingOtherBuyID, otherOwnerID, 99, 10, Side::Buy, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfSellRequest = newOrderRequestHelper(incomingSelfSellID, sameOwnerID, 99, 10, Side::Sell, OrderType::Limit, 1002);
    OrderPtr restingSelfBuy = engine.submit(restingSelfBuyRequest).order;
    OrderPtr restingOtherBuy = engine.submit(restingOtherBuyRequest).order;

    SubmitResult result = engine.submit(incomingSelfSellRequest);

    OrderPtr incomingSelfSell = result.order;
    EXPECT_EQ(result.reason, RejectionReason::SelfTradePrevention);
    EXPECT_EQ(incomingSelfSell->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(incomingSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfSellID));
    EXPECT_EQ(restingSelfBuy->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(restingSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(restingSelfBuyID));
    EXPECT_EQ(restingOtherBuy->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(restingOtherBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(restingOtherBuyID));
}

TEST_F(MatchingEngineCancelIncomingSTPTest, Submit_BuyPricedBelowSelfSell_FillsOtherSellAndRestsRemainder) {
    OwnerID sameOwnerID = 1;
    OwnerID otherOwnerID = 2;
    OrderID restingOtherSellID = 1;
    OrderID restingSelfSellID = 2;
    OrderID incomingSelfBuyID = 3;
    NewOrderRequest restingOtherSellRequest = newOrderRequestHelper(restingOtherSellID, otherOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1000);
    NewOrderRequest restingSelfSellRequest = newOrderRequestHelper(restingSelfSellID, sameOwnerID, 101, 10, Side::Sell, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfBuyRequest = newOrderRequestHelper(incomingSelfBuyID, sameOwnerID, 100, 15, Side::Buy, OrderType::Limit, 1002);
    OrderPtr restingOtherSell = engine.submit(restingOtherSellRequest).order;
    OrderPtr restingSelfSell = engine.submit(restingSelfSellRequest).order;

    SubmitResult result = engine.submit(incomingSelfBuyRequest);

    OrderPtr incomingSelfBuy = result.order;
    EXPECT_EQ(result.reason, RejectionReason::None);
    EXPECT_EQ(incomingSelfBuy->getStatus(), OrderStatus::PartiallyExecuted);
    EXPECT_EQ(incomingSelfBuy->getQty(), static_cast<Quantity>(5));
    EXPECT_TRUE(orderBook.doesOrderExist(incomingSelfBuyID));
    EXPECT_EQ(restingOtherSell->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(restingOtherSell->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(restingOtherSellID));
    EXPECT_EQ(restingSelfSell->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(restingSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(restingSelfSellID));
}

TEST_F(MatchingEngineCancelIncomingSTPTest, Submit_SellPricedAboveSelfBuy_FillsOtherBuyAndRestsRemainder) {
    OwnerID sameOwnerID = 1;
    OwnerID otherOwnerID = 2;
    OrderID restingOtherBuyID = 1;
    OrderID restingSelfBuyID = 2;
    OrderID incomingSelfSellID = 3;
    NewOrderRequest restingOtherBuyRequest = newOrderRequestHelper(restingOtherBuyID, otherOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1000);
    NewOrderRequest restingSelfBuyRequest = newOrderRequestHelper(restingSelfBuyID, sameOwnerID, 99, 10, Side::Buy, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfSellRequest = newOrderRequestHelper(incomingSelfSellID, sameOwnerID, 100, 15, Side::Sell, OrderType::Limit, 1002);
    OrderPtr restingOtherBuy = engine.submit(restingOtherBuyRequest).order;
    OrderPtr restingSelfBuy = engine.submit(restingSelfBuyRequest).order;

    SubmitResult result = engine.submit(incomingSelfSellRequest);

    OrderPtr incomingSelfSell = result.order;
    EXPECT_EQ(result.reason, RejectionReason::None);
    EXPECT_EQ(incomingSelfSell->getStatus(), OrderStatus::PartiallyExecuted);
    EXPECT_EQ(incomingSelfSell->getQty(), static_cast<Quantity>(5));
    EXPECT_TRUE(orderBook.doesOrderExist(incomingSelfSellID));
    EXPECT_EQ(restingOtherBuy->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(restingOtherBuy->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(restingOtherBuyID));
    EXPECT_EQ(restingSelfBuy->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(restingSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(restingSelfBuyID));
}

TEST_F(MatchingEngineCancelIncomingSTPTest, Submit_BuyFillsOtherSellAtBetterPriceThenReachesSelfSell_CancelsIncomingRemainderAndKeepsSelfSellUntouched) {
    OwnerID sameOwnerID = 1;
    OwnerID otherOwnerID = 2;
    OrderID restingOtherSellID = 1;
    OrderID restingSelfSellID = 2;
    OrderID incomingSelfBuyID = 3;
    NewOrderRequest restingOtherSellRequest = newOrderRequestHelper(restingOtherSellID, otherOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1000);
    NewOrderRequest restingSelfSellRequest = newOrderRequestHelper(restingSelfSellID, sameOwnerID, 101, 10, Side::Sell, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfBuyRequest = newOrderRequestHelper(incomingSelfBuyID, sameOwnerID, 101, 15, Side::Buy, OrderType::Limit, 1002);
    OrderPtr restingOtherSell = engine.submit(restingOtherSellRequest).order;
    OrderPtr restingSelfSell = engine.submit(restingSelfSellRequest).order;

    SubmitResult result = engine.submit(incomingSelfBuyRequest);

    OrderPtr incomingSelfBuy = result.order;
    EXPECT_EQ(result.reason, RejectionReason::SelfTradePrevention);
    EXPECT_EQ(incomingSelfBuy->getStatus(), OrderStatus::CancelledAfterPartialExecution);
    EXPECT_EQ(incomingSelfBuy->getQty(), static_cast<Quantity>(5));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfBuyID));
    EXPECT_EQ(restingOtherSell->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(restingOtherSell->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(restingOtherSellID));
    EXPECT_EQ(restingSelfSell->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(restingSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(restingSelfSellID));
}

TEST_F(MatchingEngineCancelIncomingSTPTest, Submit_SellFillsOtherBuyAtBetterPriceThenReachesSelfBuy_CancelsIncomingRemainderAndKeepsSelfBuyUntouched) {
    OwnerID sameOwnerID = 1;
    OwnerID otherOwnerID = 2;
    OrderID restingOtherBuyID = 1;
    OrderID restingSelfBuyID = 2;
    OrderID incomingSelfSellID = 3;
    NewOrderRequest restingOtherBuyRequest = newOrderRequestHelper(restingOtherBuyID, otherOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1000);
    NewOrderRequest restingSelfBuyRequest = newOrderRequestHelper(restingSelfBuyID, sameOwnerID, 99, 10, Side::Buy, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfSellRequest = newOrderRequestHelper(incomingSelfSellID, sameOwnerID, 99, 15, Side::Sell, OrderType::Limit, 1002);
    OrderPtr restingOtherBuy = engine.submit(restingOtherBuyRequest).order;
    OrderPtr restingSelfBuy = engine.submit(restingSelfBuyRequest).order;

    SubmitResult result = engine.submit(incomingSelfSellRequest);

    OrderPtr incomingSelfSell = result.order;
    EXPECT_EQ(result.reason, RejectionReason::SelfTradePrevention);
    EXPECT_EQ(incomingSelfSell->getStatus(), OrderStatus::CancelledAfterPartialExecution);
    EXPECT_EQ(incomingSelfSell->getQty(), static_cast<Quantity>(5));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfSellID));
    EXPECT_EQ(restingOtherBuy->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(restingOtherBuy->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(restingOtherBuyID));
    EXPECT_EQ(restingSelfBuy->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(restingSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(restingSelfBuyID));
}

TEST_F(MatchingEngineCancelIncomingSTPTest, Submit_BuyReachesSelfSellsAtTwoLevels_CancelsOnlyIncoming) {
    OwnerID sameOwnerID = 1;
    OrderID betterRestingSelfSellID = 1;
    OrderID worseRestingSelfSellID = 2;
    OrderID incomingSelfBuyID = 3;
    NewOrderRequest betterRestingSelfSellRequest = newOrderRequestHelper(betterRestingSelfSellID, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1000);
    NewOrderRequest worseRestingSelfSellRequest = newOrderRequestHelper(worseRestingSelfSellID, sameOwnerID, 101, 10, Side::Sell, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfBuyRequest = newOrderRequestHelper(incomingSelfBuyID, sameOwnerID, 101, 20, Side::Buy, OrderType::Limit, 1002);
    OrderPtr betterRestingSelfSell = engine.submit(betterRestingSelfSellRequest).order;
    OrderPtr worseRestingSelfSell = engine.submit(worseRestingSelfSellRequest).order;

    SubmitResult result = engine.submit(incomingSelfBuyRequest);

    OrderPtr incomingSelfBuy = result.order;
    EXPECT_EQ(result.reason, RejectionReason::SelfTradePrevention);
    EXPECT_EQ(incomingSelfBuy->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(incomingSelfBuy->getQty(), static_cast<Quantity>(20));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfBuyID));
    EXPECT_EQ(betterRestingSelfSell->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(betterRestingSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(betterRestingSelfSellID));
    EXPECT_EQ(worseRestingSelfSell->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(worseRestingSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(worseRestingSelfSellID));
}

TEST_F(MatchingEngineCancelIncomingSTPTest, Submit_SellReachesSelfBuysAtTwoLevels_CancelsOnlyIncoming) {
    OwnerID sameOwnerID = 1;
    OrderID betterRestingSelfBuyID = 1;
    OrderID worseRestingSelfBuyID = 2;
    OrderID incomingSelfSellID = 3;
    NewOrderRequest betterRestingSelfBuyRequest = newOrderRequestHelper(betterRestingSelfBuyID, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1000);
    NewOrderRequest worseRestingSelfBuyRequest = newOrderRequestHelper(worseRestingSelfBuyID, sameOwnerID, 99, 10, Side::Buy, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfSellRequest = newOrderRequestHelper(incomingSelfSellID, sameOwnerID, 99, 20, Side::Sell, OrderType::Limit, 1002);
    OrderPtr betterRestingSelfBuy = engine.submit(betterRestingSelfBuyRequest).order;
    OrderPtr worseRestingSelfBuy = engine.submit(worseRestingSelfBuyRequest).order;

    SubmitResult result = engine.submit(incomingSelfSellRequest);

    OrderPtr incomingSelfSell = result.order;
    EXPECT_EQ(result.reason, RejectionReason::SelfTradePrevention);
    EXPECT_EQ(incomingSelfSell->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(incomingSelfSell->getQty(), static_cast<Quantity>(20));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfSellID));
    EXPECT_EQ(betterRestingSelfBuy->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(betterRestingSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(betterRestingSelfBuyID));
    EXPECT_EQ(worseRestingSelfBuy->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(worseRestingSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(worseRestingSelfBuyID));
}

// =====================================================================
// Market order self-trade
// =====================================================================

TEST_F(MatchingEngineCancelIncomingSTPTest, Submit_MarketBuyAgainstRestingSelfSell_CancelsIncomingAndKeepsResting) {
    OwnerID sameOwnerID = 1;
    OrderID restingSelfSellID = 1;
    OrderID incomingSelfBuyID = 2;
    NewOrderRequest restingSelfSellRequest = newOrderRequestHelper(restingSelfSellID, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1000);
    NewOrderRequest incomingSelfBuyRequest = newOrderRequestHelper(incomingSelfBuyID, sameOwnerID, 0, 10, Side::Buy, OrderType::Market, 1001);
    OrderPtr restingSelfSell = engine.submit(restingSelfSellRequest).order;

    SubmitResult result = engine.submit(incomingSelfBuyRequest);

    OrderPtr incomingSelfBuy = result.order;
    EXPECT_EQ(result.reason, RejectionReason::SelfTradePrevention);
    EXPECT_EQ(incomingSelfBuy->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(incomingSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfBuyID));
    EXPECT_EQ(restingSelfSell->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(restingSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(restingSelfSellID));
}

TEST_F(MatchingEngineCancelIncomingSTPTest, Submit_MarketSellAgainstRestingSelfBuy_CancelsIncomingAndKeepsResting) {
    OwnerID sameOwnerID = 1;
    OrderID restingSelfBuyID = 1;
    OrderID incomingSelfSellID = 2;
    NewOrderRequest restingSelfBuyRequest = newOrderRequestHelper(restingSelfBuyID, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1000);
    NewOrderRequest incomingSelfSellRequest = newOrderRequestHelper(incomingSelfSellID, sameOwnerID, 0, 10, Side::Sell, OrderType::Market, 1001);
    OrderPtr restingSelfBuy = engine.submit(restingSelfBuyRequest).order;

    SubmitResult result = engine.submit(incomingSelfSellRequest);

    OrderPtr incomingSelfSell = result.order;
    EXPECT_EQ(result.reason, RejectionReason::SelfTradePrevention);
    EXPECT_EQ(incomingSelfSell->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(incomingSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfSellID));
    EXPECT_EQ(restingSelfBuy->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(restingSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(restingSelfBuyID));
}

TEST_F(MatchingEngineCancelIncomingSTPTest, Submit_MarketBuyFullyFillsAgainstOtherSellBeforeReachingSelfSell_LeavesSelfSellUntouched) {
    OwnerID sameOwnerID = 1;
    OwnerID otherOwnerID = 2;
    OrderID restingOtherSellID = 1;
    OrderID restingSelfSellID = 2;
    OrderID incomingSelfBuyID = 3;
    NewOrderRequest restingOtherSellRequest = newOrderRequestHelper(restingOtherSellID, otherOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1000);
    NewOrderRequest restingSelfSellRequest = newOrderRequestHelper(restingSelfSellID, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfBuyRequest = newOrderRequestHelper(incomingSelfBuyID, sameOwnerID, 0, 10, Side::Buy, OrderType::Market, 1002);
    OrderPtr restingOtherSell = engine.submit(restingOtherSellRequest).order;
    OrderPtr restingSelfSell = engine.submit(restingSelfSellRequest).order;

    SubmitResult result = engine.submit(incomingSelfBuyRequest);

    OrderPtr incomingSelfBuy = result.order;
    EXPECT_EQ(result.reason, RejectionReason::None);
    EXPECT_EQ(incomingSelfBuy->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(incomingSelfBuy->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfBuyID));
    EXPECT_EQ(restingOtherSell->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(restingOtherSell->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(restingOtherSellID));
    EXPECT_EQ(restingSelfSell->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(restingSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(restingSelfSellID));
}

TEST_F(MatchingEngineCancelIncomingSTPTest, Submit_MarketSellFullyFillsAgainstOtherBuyBeforeReachingSelfBuy_LeavesSelfBuyUntouched) {
    OwnerID sameOwnerID = 1;
    OwnerID otherOwnerID = 2;
    OrderID restingOtherBuyID = 1;
    OrderID restingSelfBuyID = 2;
    OrderID incomingSelfSellID = 3;
    NewOrderRequest restingOtherBuyRequest = newOrderRequestHelper(restingOtherBuyID, otherOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1000);
    NewOrderRequest restingSelfBuyRequest = newOrderRequestHelper(restingSelfBuyID, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfSellRequest = newOrderRequestHelper(incomingSelfSellID, sameOwnerID, 0, 10, Side::Sell, OrderType::Market, 1002);
    OrderPtr restingOtherBuy = engine.submit(restingOtherBuyRequest).order;
    OrderPtr restingSelfBuy = engine.submit(restingSelfBuyRequest).order;

    SubmitResult result = engine.submit(incomingSelfSellRequest);

    OrderPtr incomingSelfSell = result.order;
    EXPECT_EQ(result.reason, RejectionReason::None);
    EXPECT_EQ(incomingSelfSell->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(incomingSelfSell->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfSellID));
    EXPECT_EQ(restingOtherBuy->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(restingOtherBuy->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(restingOtherBuyID));
    EXPECT_EQ(restingSelfBuy->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(restingSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(restingSelfBuyID));
}

TEST_F(MatchingEngineCancelIncomingSTPTest, Submit_MarketBuyPartlyFillsAgainstOtherSellThenReachesSelfSell_CancelsIncomingRemainderAndKeepsSelfSellUntouched) {
    OwnerID sameOwnerID = 1;
    OwnerID otherOwnerID = 2;
    OrderID restingOtherSellID = 1;
    OrderID restingSelfSellID = 2;
    OrderID incomingSelfBuyID = 3;
    NewOrderRequest restingOtherSellRequest = newOrderRequestHelper(restingOtherSellID, otherOwnerID, 100, 5, Side::Sell, OrderType::Limit, 1000);
    NewOrderRequest restingSelfSellRequest = newOrderRequestHelper(restingSelfSellID, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfBuyRequest = newOrderRequestHelper(incomingSelfBuyID, sameOwnerID, 0, 10, Side::Buy, OrderType::Market, 1002);
    OrderPtr restingOtherSell = engine.submit(restingOtherSellRequest).order;
    OrderPtr restingSelfSell = engine.submit(restingSelfSellRequest).order;

    SubmitResult result = engine.submit(incomingSelfBuyRequest);

    OrderPtr incomingSelfBuy = result.order;
    EXPECT_EQ(result.reason, RejectionReason::SelfTradePrevention);
    EXPECT_EQ(incomingSelfBuy->getStatus(), OrderStatus::CancelledAfterPartialExecution);
    EXPECT_EQ(incomingSelfBuy->getQty(), static_cast<Quantity>(5));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfBuyID));
    EXPECT_EQ(restingOtherSell->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(restingOtherSell->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(restingOtherSellID));
    EXPECT_EQ(restingSelfSell->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(restingSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(restingSelfSellID));
}

TEST_F(MatchingEngineCancelIncomingSTPTest, Submit_MarketSellPartlyFillsAgainstOtherBuyThenReachesSelfBuy_CancelsIncomingRemainderAndKeepsSelfBuyUntouched) {
    OwnerID sameOwnerID = 1;
    OwnerID otherOwnerID = 2;
    OrderID restingOtherBuyID = 1;
    OrderID restingSelfBuyID = 2;
    OrderID incomingSelfSellID = 3;
    NewOrderRequest restingOtherBuyRequest = newOrderRequestHelper(restingOtherBuyID, otherOwnerID, 100, 5, Side::Buy, OrderType::Limit, 1000);
    NewOrderRequest restingSelfBuyRequest = newOrderRequestHelper(restingSelfBuyID, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfSellRequest = newOrderRequestHelper(incomingSelfSellID, sameOwnerID, 0, 10, Side::Sell, OrderType::Market, 1002);
    OrderPtr restingOtherBuy = engine.submit(restingOtherBuyRequest).order;
    OrderPtr restingSelfBuy = engine.submit(restingSelfBuyRequest).order;

    SubmitResult result = engine.submit(incomingSelfSellRequest);

    OrderPtr incomingSelfSell = result.order;
    EXPECT_EQ(result.reason, RejectionReason::SelfTradePrevention);
    EXPECT_EQ(incomingSelfSell->getStatus(), OrderStatus::CancelledAfterPartialExecution);
    EXPECT_EQ(incomingSelfSell->getQty(), static_cast<Quantity>(5));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfSellID));
    EXPECT_EQ(restingOtherBuy->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(restingOtherBuy->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(restingOtherBuyID));
    EXPECT_EQ(restingSelfBuy->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(restingSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(restingSelfBuyID));
}

TEST_F(MatchingEngineCancelIncomingSTPTest, Submit_MarketBuyReachesTwoRestingSelfSells_CancelsOnlyIncoming) {
    OwnerID sameOwnerID = 1;
    OrderID firstRestingSelfSellID = 1;
    OrderID secondRestingSelfSellID = 2;
    OrderID incomingSelfBuyID = 3;
    NewOrderRequest firstRestingSelfSellRequest = newOrderRequestHelper(firstRestingSelfSellID, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1000);
    NewOrderRequest secondRestingSelfSellRequest = newOrderRequestHelper(secondRestingSelfSellID, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfBuyRequest = newOrderRequestHelper(incomingSelfBuyID, sameOwnerID, 0, 10, Side::Buy, OrderType::Market, 1002);
    OrderPtr firstRestingSelfSell = engine.submit(firstRestingSelfSellRequest).order;
    OrderPtr secondRestingSelfSell = engine.submit(secondRestingSelfSellRequest).order;

    SubmitResult result = engine.submit(incomingSelfBuyRequest);

    OrderPtr incomingSelfBuy = result.order;
    EXPECT_EQ(result.reason, RejectionReason::SelfTradePrevention);
    EXPECT_EQ(incomingSelfBuy->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(incomingSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfBuyID));
    EXPECT_EQ(firstRestingSelfSell->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(firstRestingSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(firstRestingSelfSellID));
    EXPECT_EQ(secondRestingSelfSell->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(secondRestingSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(secondRestingSelfSellID));
}

TEST_F(MatchingEngineCancelIncomingSTPTest, Submit_MarketSellReachesTwoRestingSelfBuys_CancelsOnlyIncoming) {
    OwnerID sameOwnerID = 1;
    OrderID firstRestingSelfBuyID = 1;
    OrderID secondRestingSelfBuyID = 2;
    OrderID incomingSelfSellID = 3;
    NewOrderRequest firstRestingSelfBuyRequest = newOrderRequestHelper(firstRestingSelfBuyID, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1000);
    NewOrderRequest secondRestingSelfBuyRequest = newOrderRequestHelper(secondRestingSelfBuyID, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfSellRequest = newOrderRequestHelper(incomingSelfSellID, sameOwnerID, 0, 10, Side::Sell, OrderType::Market, 1002);
    OrderPtr firstRestingSelfBuy = engine.submit(firstRestingSelfBuyRequest).order;
    OrderPtr secondRestingSelfBuy = engine.submit(secondRestingSelfBuyRequest).order;

    SubmitResult result = engine.submit(incomingSelfSellRequest);

    OrderPtr incomingSelfSell = result.order;
    EXPECT_EQ(result.reason, RejectionReason::SelfTradePrevention);
    EXPECT_EQ(incomingSelfSell->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(incomingSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfSellID));
    EXPECT_EQ(firstRestingSelfBuy->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(firstRestingSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(firstRestingSelfBuyID));
    EXPECT_EQ(secondRestingSelfBuy->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(secondRestingSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(secondRestingSelfBuyID));
}

TEST_F(MatchingEngineCancelIncomingSTPTest, Submit_MarketBuyReachesSelfSellQueuedBeforeOtherSell_CancelsOnlyIncoming) {
    OwnerID sameOwnerID = 1;
    OwnerID otherOwnerID = 2;
    OrderID restingSelfSellID = 1;
    OrderID restingOtherSellID = 2;
    OrderID incomingSelfBuyID = 3;
    NewOrderRequest restingSelfSellRequest = newOrderRequestHelper(restingSelfSellID, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1000);
    NewOrderRequest restingOtherSellRequest = newOrderRequestHelper(restingOtherSellID, otherOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfBuyRequest = newOrderRequestHelper(incomingSelfBuyID, sameOwnerID, 0, 10, Side::Buy, OrderType::Market, 1002);
    OrderPtr restingSelfSell = engine.submit(restingSelfSellRequest).order;
    OrderPtr restingOtherSell = engine.submit(restingOtherSellRequest).order;

    SubmitResult result = engine.submit(incomingSelfBuyRequest);

    OrderPtr incomingSelfBuy = result.order;
    EXPECT_EQ(result.reason, RejectionReason::SelfTradePrevention);
    EXPECT_EQ(incomingSelfBuy->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(incomingSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfBuyID));
    EXPECT_EQ(restingSelfSell->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(restingSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(restingSelfSellID));
    EXPECT_EQ(restingOtherSell->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(restingOtherSell->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(restingOtherSellID));
}

TEST_F(MatchingEngineCancelIncomingSTPTest, Submit_MarketSellReachesSelfBuyQueuedBeforeOtherBuy_CancelsOnlyIncoming) {
    OwnerID sameOwnerID = 1;
    OwnerID otherOwnerID = 2;
    OrderID restingSelfBuyID = 1;
    OrderID restingOtherBuyID = 2;
    OrderID incomingSelfSellID = 3;
    NewOrderRequest restingSelfBuyRequest = newOrderRequestHelper(restingSelfBuyID, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1000);
    NewOrderRequest restingOtherBuyRequest = newOrderRequestHelper(restingOtherBuyID, otherOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfSellRequest = newOrderRequestHelper(incomingSelfSellID, sameOwnerID, 0, 10, Side::Sell, OrderType::Market, 1002);
    OrderPtr restingSelfBuy = engine.submit(restingSelfBuyRequest).order;
    OrderPtr restingOtherBuy = engine.submit(restingOtherBuyRequest).order;

    SubmitResult result = engine.submit(incomingSelfSellRequest);

    OrderPtr incomingSelfSell = result.order;
    EXPECT_EQ(result.reason, RejectionReason::SelfTradePrevention);
    EXPECT_EQ(incomingSelfSell->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(incomingSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfSellID));
    EXPECT_EQ(restingSelfBuy->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(restingSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(restingSelfBuyID));
    EXPECT_EQ(restingOtherBuy->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(restingOtherBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(restingOtherBuyID));
}

// =====================================================================
// Market order self-trade across price levels
// =====================================================================

TEST_F(MatchingEngineCancelIncomingSTPTest, Submit_MarketBuyReachesSelfSellAtBetterPriceBeforeOtherSell_CancelsOnlyIncoming) {
    OwnerID sameOwnerID = 1;
    OwnerID otherOwnerID = 2;
    OrderID restingSelfSellID = 1;
    OrderID restingOtherSellID = 2;
    OrderID incomingSelfBuyID = 3;
    NewOrderRequest restingSelfSellRequest = newOrderRequestHelper(restingSelfSellID, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1000);
    NewOrderRequest restingOtherSellRequest = newOrderRequestHelper(restingOtherSellID, otherOwnerID, 101, 10, Side::Sell, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfBuyRequest = newOrderRequestHelper(incomingSelfBuyID, sameOwnerID, 0, 10, Side::Buy, OrderType::Market, 1002);
    OrderPtr restingSelfSell = engine.submit(restingSelfSellRequest).order;
    OrderPtr restingOtherSell = engine.submit(restingOtherSellRequest).order;

    SubmitResult result = engine.submit(incomingSelfBuyRequest);

    OrderPtr incomingSelfBuy = result.order;
    EXPECT_EQ(result.reason, RejectionReason::SelfTradePrevention);
    EXPECT_EQ(incomingSelfBuy->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(incomingSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfBuyID));
    EXPECT_EQ(restingSelfSell->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(restingSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(restingSelfSellID));
    EXPECT_EQ(restingOtherSell->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(restingOtherSell->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(restingOtherSellID));
}

TEST_F(MatchingEngineCancelIncomingSTPTest, Submit_MarketSellReachesSelfBuyAtBetterPriceBeforeOtherBuy_CancelsOnlyIncoming) {
    OwnerID sameOwnerID = 1;
    OwnerID otherOwnerID = 2;
    OrderID restingSelfBuyID = 1;
    OrderID restingOtherBuyID = 2;
    OrderID incomingSelfSellID = 3;
    NewOrderRequest restingSelfBuyRequest = newOrderRequestHelper(restingSelfBuyID, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1000);
    NewOrderRequest restingOtherBuyRequest = newOrderRequestHelper(restingOtherBuyID, otherOwnerID, 99, 10, Side::Buy, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfSellRequest = newOrderRequestHelper(incomingSelfSellID, sameOwnerID, 0, 10, Side::Sell, OrderType::Market, 1002);
    OrderPtr restingSelfBuy = engine.submit(restingSelfBuyRequest).order;
    OrderPtr restingOtherBuy = engine.submit(restingOtherBuyRequest).order;

    SubmitResult result = engine.submit(incomingSelfSellRequest);

    OrderPtr incomingSelfSell = result.order;
    EXPECT_EQ(result.reason, RejectionReason::SelfTradePrevention);
    EXPECT_EQ(incomingSelfSell->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(incomingSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfSellID));
    EXPECT_EQ(restingSelfBuy->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(restingSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(restingSelfBuyID));
    EXPECT_EQ(restingOtherBuy->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(restingOtherBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(restingOtherBuyID));
}

TEST_F(MatchingEngineCancelIncomingSTPTest, Submit_MarketBuyFillsOtherSellAtBetterPriceThenReachesSelfSell_CancelsIncomingRemainderAndKeepsSelfSellUntouched) {
    OwnerID sameOwnerID = 1;
    OwnerID otherOwnerID = 2;
    OrderID restingOtherSellID = 1;
    OrderID restingSelfSellID = 2;
    OrderID incomingSelfBuyID = 3;
    NewOrderRequest restingOtherSellRequest = newOrderRequestHelper(restingOtherSellID, otherOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1000);
    NewOrderRequest restingSelfSellRequest = newOrderRequestHelper(restingSelfSellID, sameOwnerID, 101, 10, Side::Sell, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfBuyRequest = newOrderRequestHelper(incomingSelfBuyID, sameOwnerID, 0, 15, Side::Buy, OrderType::Market, 1002);
    OrderPtr restingOtherSell = engine.submit(restingOtherSellRequest).order;
    OrderPtr restingSelfSell = engine.submit(restingSelfSellRequest).order;

    SubmitResult result = engine.submit(incomingSelfBuyRequest);

    OrderPtr incomingSelfBuy = result.order;
    EXPECT_EQ(result.reason, RejectionReason::SelfTradePrevention);
    EXPECT_EQ(incomingSelfBuy->getStatus(), OrderStatus::CancelledAfterPartialExecution);
    EXPECT_EQ(incomingSelfBuy->getQty(), static_cast<Quantity>(5));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfBuyID));
    EXPECT_EQ(restingOtherSell->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(restingOtherSell->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(restingOtherSellID));
    EXPECT_EQ(restingSelfSell->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(restingSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(restingSelfSellID));
}

TEST_F(MatchingEngineCancelIncomingSTPTest, Submit_MarketSellFillsOtherBuyAtBetterPriceThenReachesSelfBuy_CancelsIncomingRemainderAndKeepsSelfBuyUntouched) {
    OwnerID sameOwnerID = 1;
    OwnerID otherOwnerID = 2;
    OrderID restingOtherBuyID = 1;
    OrderID restingSelfBuyID = 2;
    OrderID incomingSelfSellID = 3;
    NewOrderRequest restingOtherBuyRequest = newOrderRequestHelper(restingOtherBuyID, otherOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1000);
    NewOrderRequest restingSelfBuyRequest = newOrderRequestHelper(restingSelfBuyID, sameOwnerID, 99, 10, Side::Buy, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfSellRequest = newOrderRequestHelper(incomingSelfSellID, sameOwnerID, 0, 15, Side::Sell, OrderType::Market, 1002);
    OrderPtr restingOtherBuy = engine.submit(restingOtherBuyRequest).order;
    OrderPtr restingSelfBuy = engine.submit(restingSelfBuyRequest).order;

    SubmitResult result = engine.submit(incomingSelfSellRequest);

    OrderPtr incomingSelfSell = result.order;
    EXPECT_EQ(result.reason, RejectionReason::SelfTradePrevention);
    EXPECT_EQ(incomingSelfSell->getStatus(), OrderStatus::CancelledAfterPartialExecution);
    EXPECT_EQ(incomingSelfSell->getQty(), static_cast<Quantity>(5));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfSellID));
    EXPECT_EQ(restingOtherBuy->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(restingOtherBuy->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(restingOtherBuyID));
    EXPECT_EQ(restingSelfBuy->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(restingSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(restingSelfBuyID));
}

TEST_F(MatchingEngineCancelIncomingSTPTest, Submit_MarketBuyReachesSelfSellsAtTwoLevels_CancelsOnlyIncoming) {
    OwnerID sameOwnerID = 1;
    OrderID betterRestingSelfSellID = 1;
    OrderID worseRestingSelfSellID = 2;
    OrderID incomingSelfBuyID = 3;
    NewOrderRequest betterRestingSelfSellRequest = newOrderRequestHelper(betterRestingSelfSellID, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1000);
    NewOrderRequest worseRestingSelfSellRequest = newOrderRequestHelper(worseRestingSelfSellID, sameOwnerID, 101, 10, Side::Sell, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfBuyRequest = newOrderRequestHelper(incomingSelfBuyID, sameOwnerID, 0, 20, Side::Buy, OrderType::Market, 1002);
    OrderPtr betterRestingSelfSell = engine.submit(betterRestingSelfSellRequest).order;
    OrderPtr worseRestingSelfSell = engine.submit(worseRestingSelfSellRequest).order;

    SubmitResult result = engine.submit(incomingSelfBuyRequest);

    OrderPtr incomingSelfBuy = result.order;
    EXPECT_EQ(result.reason, RejectionReason::SelfTradePrevention);
    EXPECT_EQ(incomingSelfBuy->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(incomingSelfBuy->getQty(), static_cast<Quantity>(20));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfBuyID));
    EXPECT_EQ(betterRestingSelfSell->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(betterRestingSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(betterRestingSelfSellID));
    EXPECT_EQ(worseRestingSelfSell->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(worseRestingSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(worseRestingSelfSellID));
}

TEST_F(MatchingEngineCancelIncomingSTPTest, Submit_MarketSellReachesSelfBuysAtTwoLevels_CancelsOnlyIncoming) {
    OwnerID sameOwnerID = 1;
    OrderID betterRestingSelfBuyID = 1;
    OrderID worseRestingSelfBuyID = 2;
    OrderID incomingSelfSellID = 3;
    NewOrderRequest betterRestingSelfBuyRequest = newOrderRequestHelper(betterRestingSelfBuyID, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1000);
    NewOrderRequest worseRestingSelfBuyRequest = newOrderRequestHelper(worseRestingSelfBuyID, sameOwnerID, 99, 10, Side::Buy, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfSellRequest = newOrderRequestHelper(incomingSelfSellID, sameOwnerID, 0, 20, Side::Sell, OrderType::Market, 1002);
    OrderPtr betterRestingSelfBuy = engine.submit(betterRestingSelfBuyRequest).order;
    OrderPtr worseRestingSelfBuy = engine.submit(worseRestingSelfBuyRequest).order;

    SubmitResult result = engine.submit(incomingSelfSellRequest);

    OrderPtr incomingSelfSell = result.order;
    EXPECT_EQ(result.reason, RejectionReason::SelfTradePrevention);
    EXPECT_EQ(incomingSelfSell->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(incomingSelfSell->getQty(), static_cast<Quantity>(20));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfSellID));
    EXPECT_EQ(betterRestingSelfBuy->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(betterRestingSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(betterRestingSelfBuyID));
    EXPECT_EQ(worseRestingSelfBuy->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(worseRestingSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(worseRestingSelfBuyID));
}

// =====================================================================
// Cancel count after a self-trade
// =====================================================================

TEST_F(MatchingEngineCancelIncomingSTPTest, Submit_BuyAgainstRestingSelfSell_CancelCountStaysZero) {
    OwnerID sameOwnerID = 1;
    NewOrderRequest restingSelfSellRequest = newOrderRequestHelper(1, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1000);
    NewOrderRequest incomingSelfBuyRequest = newOrderRequestHelper(2, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1001);
    engine.submit(restingSelfSellRequest);

    engine.submit(incomingSelfBuyRequest);

    EXPECT_EQ(orderBook.getOrderCancellationCount(), static_cast<Count>(0));
}

TEST_F(MatchingEngineCancelIncomingSTPTest, Submit_SellAgainstRestingSelfBuy_CancelCountStaysZero) {
    OwnerID sameOwnerID = 1;
    NewOrderRequest restingSelfBuyRequest = newOrderRequestHelper(1, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1000);
    NewOrderRequest incomingSelfSellRequest = newOrderRequestHelper(2, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1001);
    engine.submit(restingSelfBuyRequest);

    engine.submit(incomingSelfSellRequest);

    EXPECT_EQ(orderBook.getOrderCancellationCount(), static_cast<Count>(0));
}

TEST_F(MatchingEngineCancelIncomingSTPTest, Submit_MarketBuyAgainstRestingSelfSell_CancelCountStaysZero) {
    OwnerID sameOwnerID = 1;
    NewOrderRequest restingSelfSellRequest = newOrderRequestHelper(1, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1000);
    NewOrderRequest incomingSelfBuyRequest = newOrderRequestHelper(2, sameOwnerID, 0, 10, Side::Buy, OrderType::Market, 1001);
    engine.submit(restingSelfSellRequest);

    engine.submit(incomingSelfBuyRequest);

    EXPECT_EQ(orderBook.getOrderCancellationCount(), static_cast<Count>(0));
}

TEST_F(MatchingEngineCancelIncomingSTPTest, Submit_MarketSellAgainstRestingSelfBuy_CancelCountStaysZero) {
    OwnerID sameOwnerID = 1;
    NewOrderRequest restingSelfBuyRequest = newOrderRequestHelper(1, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1000);
    NewOrderRequest incomingSelfSellRequest = newOrderRequestHelper(2, sameOwnerID, 0, 10, Side::Sell, OrderType::Market, 1001);
    engine.submit(restingSelfBuyRequest);

    engine.submit(incomingSelfSellRequest);

    EXPECT_EQ(orderBook.getOrderCancellationCount(), static_cast<Count>(0));
}

// =====================================================================
// Trade count and volume after a self-trade
// =====================================================================

TEST_F(MatchingEngineCancelIncomingSTPTest, Submit_BuyAgainstRestingSelfSell_TradeCountAndVolumeStayZero) {
    OwnerID sameOwnerID = 1;
    NewOrderRequest restingSelfSellRequest = newOrderRequestHelper(1, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1000);
    NewOrderRequest incomingSelfBuyRequest = newOrderRequestHelper(2, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1001);
    engine.submit(restingSelfSellRequest);

    engine.submit(incomingSelfBuyRequest);

    EXPECT_EQ(orderBook.getTradeExecutionCount(), static_cast<Count>(0));
    EXPECT_EQ(orderBook.getTotalVolumeTraded(), static_cast<AggregateQuantity>(0));
}

TEST_F(MatchingEngineCancelIncomingSTPTest, Submit_SellAgainstRestingSelfBuy_TradeCountAndVolumeStayZero) {
    OwnerID sameOwnerID = 1;
    NewOrderRequest restingSelfBuyRequest = newOrderRequestHelper(1, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1000);
    NewOrderRequest incomingSelfSellRequest = newOrderRequestHelper(2, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1001);
    engine.submit(restingSelfBuyRequest);

    engine.submit(incomingSelfSellRequest);

    EXPECT_EQ(orderBook.getTradeExecutionCount(), static_cast<Count>(0));
    EXPECT_EQ(orderBook.getTotalVolumeTraded(), static_cast<AggregateQuantity>(0));
}

TEST_F(MatchingEngineCancelIncomingSTPTest, Submit_MarketBuyAgainstRestingSelfSell_TradeCountAndVolumeStayZero) {
    OwnerID sameOwnerID = 1;
    NewOrderRequest restingSelfSellRequest = newOrderRequestHelper(1, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1000);
    NewOrderRequest incomingSelfBuyRequest = newOrderRequestHelper(2, sameOwnerID, 0, 10, Side::Buy, OrderType::Market, 1001);
    engine.submit(restingSelfSellRequest);

    engine.submit(incomingSelfBuyRequest);

    EXPECT_EQ(orderBook.getTradeExecutionCount(), static_cast<Count>(0));
    EXPECT_EQ(orderBook.getTotalVolumeTraded(), static_cast<AggregateQuantity>(0));
}

TEST_F(MatchingEngineCancelIncomingSTPTest, Submit_MarketSellAgainstRestingSelfBuy_TradeCountAndVolumeStayZero) {
    OwnerID sameOwnerID = 1;
    NewOrderRequest restingSelfBuyRequest = newOrderRequestHelper(1, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1000);
    NewOrderRequest incomingSelfSellRequest = newOrderRequestHelper(2, sameOwnerID, 0, 10, Side::Sell, OrderType::Market, 1001);
    engine.submit(restingSelfBuyRequest);

    engine.submit(incomingSelfSellRequest);

    EXPECT_EQ(orderBook.getTradeExecutionCount(), static_cast<Count>(0));
    EXPECT_EQ(orderBook.getTotalVolumeTraded(), static_cast<AggregateQuantity>(0));
}

TEST_F(MatchingEngineCancelIncomingSTPTest, Submit_BuyPartlyFillsAgainstOtherSellThenReachesSelfSell_CountsOnlyTheFillWithTheOtherSell) {
    OwnerID sameOwnerID = 1;
    OwnerID otherOwnerID = 2;
    NewOrderRequest restingOtherSellRequest = newOrderRequestHelper(1, otherOwnerID, 100, 5, Side::Sell, OrderType::Limit, 1000);
    NewOrderRequest restingSelfSellRequest = newOrderRequestHelper(2, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfBuyRequest = newOrderRequestHelper(3, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1002);
    engine.submit(restingOtherSellRequest);
    engine.submit(restingSelfSellRequest);

    engine.submit(incomingSelfBuyRequest);

    EXPECT_EQ(orderBook.getTradeExecutionCount(), static_cast<Count>(1));
    EXPECT_EQ(orderBook.getTotalVolumeTraded(), static_cast<AggregateQuantity>(5));
}

TEST_F(MatchingEngineCancelIncomingSTPTest, Submit_SellPartlyFillsAgainstOtherBuyThenReachesSelfBuy_CountsOnlyTheFillWithTheOtherBuy) {
    OwnerID sameOwnerID = 1;
    OwnerID otherOwnerID = 2;
    NewOrderRequest restingOtherBuyRequest = newOrderRequestHelper(1, otherOwnerID, 100, 5, Side::Buy, OrderType::Limit, 1000);
    NewOrderRequest restingSelfBuyRequest = newOrderRequestHelper(2, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfSellRequest = newOrderRequestHelper(3, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1002);
    engine.submit(restingOtherBuyRequest);
    engine.submit(restingSelfBuyRequest);

    engine.submit(incomingSelfSellRequest);

    EXPECT_EQ(orderBook.getTradeExecutionCount(), static_cast<Count>(1));
    EXPECT_EQ(orderBook.getTotalVolumeTraded(), static_cast<AggregateQuantity>(5));
}

TEST_F(MatchingEngineCancelIncomingSTPTest, Submit_MarketBuyPartlyFillsAgainstOtherSellThenReachesSelfSell_CountsOnlyTheFillWithTheOtherSell) {
    OwnerID sameOwnerID = 1;
    OwnerID otherOwnerID = 2;
    NewOrderRequest restingOtherSellRequest = newOrderRequestHelper(1, otherOwnerID, 100, 5, Side::Sell, OrderType::Limit, 1000);
    NewOrderRequest restingSelfSellRequest = newOrderRequestHelper(2, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfBuyRequest = newOrderRequestHelper(3, sameOwnerID, 0, 10, Side::Buy, OrderType::Market, 1002);
    engine.submit(restingOtherSellRequest);
    engine.submit(restingSelfSellRequest);

    engine.submit(incomingSelfBuyRequest);

    EXPECT_EQ(orderBook.getTradeExecutionCount(), static_cast<Count>(1));
    EXPECT_EQ(orderBook.getTotalVolumeTraded(), static_cast<AggregateQuantity>(5));
}

TEST_F(MatchingEngineCancelIncomingSTPTest, Submit_MarketSellPartlyFillsAgainstOtherBuyThenReachesSelfBuy_CountsOnlyTheFillWithTheOtherBuy) {
    OwnerID sameOwnerID = 1;
    OwnerID otherOwnerID = 2;
    NewOrderRequest restingOtherBuyRequest = newOrderRequestHelper(1, otherOwnerID, 100, 5, Side::Buy, OrderType::Limit, 1000);
    NewOrderRequest restingSelfBuyRequest = newOrderRequestHelper(2, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfSellRequest = newOrderRequestHelper(3, sameOwnerID, 0, 10, Side::Sell, OrderType::Market, 1002);
    engine.submit(restingOtherBuyRequest);
    engine.submit(restingSelfBuyRequest);

    engine.submit(incomingSelfSellRequest);

    EXPECT_EQ(orderBook.getTradeExecutionCount(), static_cast<Count>(1));
    EXPECT_EQ(orderBook.getTotalVolumeTraded(), static_cast<AggregateQuantity>(5));
}
