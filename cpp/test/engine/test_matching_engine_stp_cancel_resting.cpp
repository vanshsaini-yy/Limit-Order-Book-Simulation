#include <gtest/gtest.h>
#include "engine/matching_engine.hpp"
#include "support/new_order.hpp"

class MatchingEngineCancelRestingSTPTest : public ::testing::Test {
protected:
    LimitOrderBook orderBook;
    CancelRestingSTP cancelRestingPolicy;
    MatchingEngine engine{&orderBook, &cancelRestingPolicy};
};

// =====================================================================
// Same-owner orders that are not a self-trade
// =====================================================================

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_SameOwnerBuyAtSamePriceAsRestingBuy_BothStayPending) {
    OwnerID sameOwnerID = 1;
    OrderID restingSelfID = 1;
    OrderID incomingSelfID = 2;
    NewOrderRequest restingSelfRequest = newOrderRequestHelper(restingSelfID, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1000);
    NewOrderRequest incomingSelfRequest = newOrderRequestHelper(incomingSelfID, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1001);
    OrderPtr restingSelf = engine.submit(restingSelfRequest).order;

    SubmitResult result = engine.submit(incomingSelfRequest);

    OrderPtr incomingSelf = result.order;
    EXPECT_EQ(result.reason, RejectionReason::None);
    EXPECT_EQ(restingSelf->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(restingSelf->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(restingSelfID));
    EXPECT_EQ(incomingSelf->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(incomingSelf->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(incomingSelfID));
}

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_SameOwnerSellAtSamePriceAsRestingSell_BothStayPending) {
    OwnerID sameOwnerID = 1;
    OrderID restingSelfID = 1;
    OrderID incomingSelfID = 2;
    NewOrderRequest restingSelfRequest = newOrderRequestHelper(restingSelfID, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1000);
    NewOrderRequest incomingSelfRequest = newOrderRequestHelper(incomingSelfID, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1001);
    OrderPtr restingSelf = engine.submit(restingSelfRequest).order;

    SubmitResult result = engine.submit(incomingSelfRequest);

    OrderPtr incomingSelf = result.order;
    EXPECT_EQ(result.reason, RejectionReason::None);
    EXPECT_EQ(restingSelf->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(restingSelf->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(restingSelfID));
    EXPECT_EQ(incomingSelf->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(incomingSelf->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(incomingSelfID));
}

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_SameOwnerBuyAtDifferentPriceFromRestingBuy_BothStayPending) {
    OwnerID sameOwnerID = 1;
    OrderID restingSelfID = 1;
    OrderID incomingSelfID = 2;
    NewOrderRequest restingSelfRequest = newOrderRequestHelper(restingSelfID, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1000);
    NewOrderRequest incomingSelfRequest = newOrderRequestHelper(incomingSelfID, sameOwnerID, 101, 10, Side::Buy, OrderType::Limit, 1001);
    OrderPtr restingSelf = engine.submit(restingSelfRequest).order;

    SubmitResult result = engine.submit(incomingSelfRequest);

    OrderPtr incomingSelf = result.order;
    EXPECT_EQ(result.reason, RejectionReason::None);
    EXPECT_EQ(restingSelf->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(restingSelf->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(restingSelfID));
    EXPECT_EQ(incomingSelf->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(incomingSelf->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(incomingSelfID));
}

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_SameOwnerSellAtDifferentPriceFromRestingSell_BothStayPending) {
    OwnerID sameOwnerID = 1;
    OrderID restingSelfID = 1;
    OrderID incomingSelfID = 2;
    NewOrderRequest restingSelfRequest = newOrderRequestHelper(restingSelfID, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1000);
    NewOrderRequest incomingSelfRequest = newOrderRequestHelper(incomingSelfID, sameOwnerID, 99, 10, Side::Sell, OrderType::Limit, 1001);
    OrderPtr restingSelf = engine.submit(restingSelfRequest).order;

    SubmitResult result = engine.submit(incomingSelfRequest);

    OrderPtr incomingSelf = result.order;
    EXPECT_EQ(result.reason, RejectionReason::None);
    EXPECT_EQ(restingSelf->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(restingSelf->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(restingSelfID));
    EXPECT_EQ(incomingSelf->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(incomingSelf->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(incomingSelfID));
}

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_SameOwnerBuyBelowRestingSell_BothStayPending) {
    OwnerID sameOwnerID = 1;
    OrderID restingSelfSellID = 1;
    OrderID incomingSelfBuyID = 2;
    NewOrderRequest restingSelfSellRequest = newOrderRequestHelper(restingSelfSellID, sameOwnerID, 101, 10, Side::Sell, OrderType::Limit, 1000);
    NewOrderRequest incomingSelfBuyRequest = newOrderRequestHelper(incomingSelfBuyID, sameOwnerID, 99, 10, Side::Buy, OrderType::Limit, 1001);
    OrderPtr restingSelfSell = engine.submit(restingSelfSellRequest).order;

    SubmitResult result = engine.submit(incomingSelfBuyRequest);

    OrderPtr incomingSelfBuy = result.order;
    EXPECT_EQ(result.reason, RejectionReason::None);
    EXPECT_EQ(restingSelfSell->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(restingSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(restingSelfSellID));
    EXPECT_EQ(incomingSelfBuy->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(incomingSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(incomingSelfBuyID));
}

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_SameOwnerSellAboveRestingBuy_BothStayPending) {
    OwnerID sameOwnerID = 1;
    OrderID restingSelfBuyID = 1;
    OrderID incomingSelfSellID = 2;
    NewOrderRequest restingSelfBuyRequest = newOrderRequestHelper(restingSelfBuyID, sameOwnerID, 99, 10, Side::Buy, OrderType::Limit, 1000);
    NewOrderRequest incomingSelfSellRequest = newOrderRequestHelper(incomingSelfSellID, sameOwnerID, 101, 10, Side::Sell, OrderType::Limit, 1001);
    OrderPtr restingSelfBuy = engine.submit(restingSelfBuyRequest).order;

    SubmitResult result = engine.submit(incomingSelfSellRequest);

    OrderPtr incomingSelfSell = result.order;
    EXPECT_EQ(result.reason, RejectionReason::None);
    EXPECT_EQ(restingSelfBuy->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(restingSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(restingSelfBuyID));
    EXPECT_EQ(incomingSelfSell->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(incomingSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(incomingSelfSellID));
}

// =====================================================================
// Limit order self-trade
// =====================================================================

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_BuyAgainstRestingSelfSell_CancelsRestingAndRestsIncoming) {
    OwnerID sameOwnerID = 1;
    OrderID restingSelfSellID = 1;
    OrderID incomingSelfBuyID = 2;
    NewOrderRequest restingSelfSellRequest = newOrderRequestHelper(restingSelfSellID, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1000);
    NewOrderRequest incomingSelfBuyRequest = newOrderRequestHelper(incomingSelfBuyID, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1001);
    OrderPtr restingSelfSell = engine.submit(restingSelfSellRequest).order;

    SubmitResult result = engine.submit(incomingSelfBuyRequest);

    OrderPtr incomingSelfBuy = result.order;
    EXPECT_EQ(result.reason, RejectionReason::None);
    EXPECT_EQ(restingSelfSell->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(restingSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(restingSelfSellID));
    EXPECT_EQ(incomingSelfBuy->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(incomingSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(incomingSelfBuyID));
}

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_SellAgainstRestingSelfBuy_CancelsRestingAndRestsIncoming) {
    OwnerID sameOwnerID = 1;
    OrderID restingSelfBuyID = 1;
    OrderID incomingSelfSellID = 2;
    NewOrderRequest restingSelfBuyRequest = newOrderRequestHelper(restingSelfBuyID, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1000);
    NewOrderRequest incomingSelfSellRequest = newOrderRequestHelper(incomingSelfSellID, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1001);
    OrderPtr restingSelfBuy = engine.submit(restingSelfBuyRequest).order;

    SubmitResult result = engine.submit(incomingSelfSellRequest);

    OrderPtr incomingSelfSell = result.order;
    EXPECT_EQ(result.reason, RejectionReason::None);
    EXPECT_EQ(restingSelfBuy->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(restingSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(restingSelfBuyID));
    EXPECT_EQ(incomingSelfSell->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(incomingSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(incomingSelfSellID));
}

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_BuyFullyFillsAgainstOtherSellBeforeReachingSelfSell_LeavesSelfSellUntouched) {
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
    EXPECT_EQ(restingOtherSell->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(restingOtherSell->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(restingOtherSellID));
    EXPECT_EQ(restingSelfSell->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(restingSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(restingSelfSellID));
    EXPECT_EQ(incomingSelfBuy->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(incomingSelfBuy->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfBuyID));
}

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_SellFullyFillsAgainstOtherBuyBeforeReachingSelfBuy_LeavesSelfBuyUntouched) {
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
    EXPECT_EQ(restingOtherBuy->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(restingOtherBuy->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(restingOtherBuyID));
    EXPECT_EQ(restingSelfBuy->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(restingSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(restingSelfBuyID));
    EXPECT_EQ(incomingSelfSell->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(incomingSelfSell->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfSellID));
}

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_BuyAgainstSelfSellThenOtherSell_CancelsSelfAndFillsOther) {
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
    EXPECT_EQ(result.reason, RejectionReason::None);
    EXPECT_EQ(restingSelfSell->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(restingSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(restingSelfSellID));
    EXPECT_EQ(restingOtherSell->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(restingOtherSell->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(restingOtherSellID));
    EXPECT_EQ(incomingSelfBuy->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(incomingSelfBuy->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfBuyID));
}

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_SellAgainstSelfBuyThenOtherBuy_CancelsSelfAndFillsOther) {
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
    EXPECT_EQ(result.reason, RejectionReason::None);
    EXPECT_EQ(restingSelfBuy->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(restingSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(restingSelfBuyID));
    EXPECT_EQ(restingOtherBuy->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(restingOtherBuy->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(restingOtherBuyID));
    EXPECT_EQ(incomingSelfSell->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(incomingSelfSell->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfSellID));
}

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_BuyAcrossOtherSellThenSelfSellThenOtherSell_CancelsSelfAndFillsBothOthers) {
    OwnerID sameOwnerID = 1;
    OwnerID otherOwnerID = 2;
    OrderID firstOtherSellID = 1;
    OrderID restingSelfSellID = 2;
    OrderID secondOtherSellID = 3;
    OrderID incomingSelfBuyID = 4;
    NewOrderRequest firstOtherSellRequest = newOrderRequestHelper(firstOtherSellID, otherOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1000);
    NewOrderRequest restingSelfSellRequest = newOrderRequestHelper(restingSelfSellID, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1001);
    NewOrderRequest secondOtherSellRequest = newOrderRequestHelper(secondOtherSellID, otherOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1002);
    NewOrderRequest incomingSelfBuyRequest = newOrderRequestHelper(incomingSelfBuyID, sameOwnerID, 100, 20, Side::Buy, OrderType::Limit, 1003);
    OrderPtr firstOtherSell = engine.submit(firstOtherSellRequest).order;
    OrderPtr restingSelfSell = engine.submit(restingSelfSellRequest).order;
    OrderPtr secondOtherSell = engine.submit(secondOtherSellRequest).order;

    SubmitResult result = engine.submit(incomingSelfBuyRequest);

    OrderPtr incomingSelfBuy = result.order;
    EXPECT_EQ(result.reason, RejectionReason::None);
    EXPECT_EQ(firstOtherSell->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(firstOtherSell->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(firstOtherSellID));
    EXPECT_EQ(restingSelfSell->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(restingSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(restingSelfSellID));
    EXPECT_EQ(secondOtherSell->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(secondOtherSell->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(secondOtherSellID));
    EXPECT_EQ(incomingSelfBuy->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(incomingSelfBuy->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfBuyID));
}

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_SellAcrossOtherBuyThenSelfBuyThenOtherBuy_CancelsSelfAndFillsBothOthers) {
    OwnerID sameOwnerID = 1;
    OwnerID otherOwnerID = 2;
    OrderID firstOtherBuyID = 1;
    OrderID restingSelfBuyID = 2;
    OrderID secondOtherBuyID = 3;
    OrderID incomingSelfSellID = 4;
    NewOrderRequest firstOtherBuyRequest = newOrderRequestHelper(firstOtherBuyID, otherOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1000);
    NewOrderRequest restingSelfBuyRequest = newOrderRequestHelper(restingSelfBuyID, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1001);
    NewOrderRequest secondOtherBuyRequest = newOrderRequestHelper(secondOtherBuyID, otherOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1002);
    NewOrderRequest incomingSelfSellRequest = newOrderRequestHelper(incomingSelfSellID, sameOwnerID, 100, 20, Side::Sell, OrderType::Limit, 1003);
    OrderPtr firstOtherBuy = engine.submit(firstOtherBuyRequest).order;
    OrderPtr restingSelfBuy = engine.submit(restingSelfBuyRequest).order;
    OrderPtr secondOtherBuy = engine.submit(secondOtherBuyRequest).order;

    SubmitResult result = engine.submit(incomingSelfSellRequest);

    OrderPtr incomingSelfSell = result.order;
    EXPECT_EQ(result.reason, RejectionReason::None);
    EXPECT_EQ(firstOtherBuy->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(firstOtherBuy->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(firstOtherBuyID));
    EXPECT_EQ(restingSelfBuy->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(restingSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(restingSelfBuyID));
    EXPECT_EQ(secondOtherBuy->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(secondOtherBuy->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(secondOtherBuyID));
    EXPECT_EQ(incomingSelfSell->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(incomingSelfSell->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfSellID));
}

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_BuyAgainstMultipleSelfSells_CancelsAllAndRestsIncoming) {
    OwnerID sameOwnerID = 1;
    OrderID firstSelfSellID = 1;
    OrderID secondSelfSellID = 2;
    OrderID incomingSelfBuyID = 3;
    NewOrderRequest firstSelfSellRequest = newOrderRequestHelper(firstSelfSellID, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1000);
    NewOrderRequest secondSelfSellRequest = newOrderRequestHelper(secondSelfSellID, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfBuyRequest = newOrderRequestHelper(incomingSelfBuyID, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1002);
    OrderPtr firstSelfSell = engine.submit(firstSelfSellRequest).order;
    OrderPtr secondSelfSell = engine.submit(secondSelfSellRequest).order;

    SubmitResult result = engine.submit(incomingSelfBuyRequest);

    OrderPtr incomingSelfBuy = result.order;
    EXPECT_EQ(result.reason, RejectionReason::None);
    EXPECT_EQ(firstSelfSell->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(firstSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(firstSelfSellID));
    EXPECT_EQ(secondSelfSell->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(secondSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(secondSelfSellID));
    EXPECT_EQ(incomingSelfBuy->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(incomingSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(incomingSelfBuyID));
}

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_SellAgainstMultipleSelfBuys_CancelsAllAndRestsIncoming) {
    OwnerID sameOwnerID = 1;
    OrderID firstSelfBuyID = 1;
    OrderID secondSelfBuyID = 2;
    OrderID incomingSelfSellID = 3;
    NewOrderRequest firstSelfBuyRequest = newOrderRequestHelper(firstSelfBuyID, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1000);
    NewOrderRequest secondSelfBuyRequest = newOrderRequestHelper(secondSelfBuyID, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfSellRequest = newOrderRequestHelper(incomingSelfSellID, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1002);
    OrderPtr firstSelfBuy = engine.submit(firstSelfBuyRequest).order;
    OrderPtr secondSelfBuy = engine.submit(secondSelfBuyRequest).order;

    SubmitResult result = engine.submit(incomingSelfSellRequest);

    OrderPtr incomingSelfSell = result.order;
    EXPECT_EQ(result.reason, RejectionReason::None);
    EXPECT_EQ(firstSelfBuy->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(firstSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(firstSelfBuyID));
    EXPECT_EQ(secondSelfBuy->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(secondSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(secondSelfBuyID));
    EXPECT_EQ(incomingSelfSell->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(incomingSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(incomingSelfSellID));
}

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_BuyPartlyFillsAgainstOtherSellThenReachesSelfSell_CancelsSelfAndRestsRemainder) {
    OwnerID sameOwnerID = 1;
    OwnerID otherOwnerID = 2;
    OrderID restingOtherSellID = 1;
    OrderID restingSelfSellID = 2;
    OrderID incomingSelfBuyID = 3;
    NewOrderRequest restingOtherSellRequest = newOrderRequestHelper(restingOtherSellID, otherOwnerID, 100, 4, Side::Sell, OrderType::Limit, 1000);
    NewOrderRequest restingSelfSellRequest = newOrderRequestHelper(restingSelfSellID, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfBuyRequest = newOrderRequestHelper(incomingSelfBuyID, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1002);
    OrderPtr restingOtherSell = engine.submit(restingOtherSellRequest).order;
    OrderPtr restingSelfSell = engine.submit(restingSelfSellRequest).order;

    SubmitResult result = engine.submit(incomingSelfBuyRequest);

    OrderPtr incomingSelfBuy = result.order;
    EXPECT_EQ(result.reason, RejectionReason::None);
    EXPECT_EQ(restingOtherSell->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(restingOtherSell->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(restingOtherSellID));
    EXPECT_EQ(restingSelfSell->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(restingSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(restingSelfSellID));
    EXPECT_EQ(incomingSelfBuy->getStatus(), OrderStatus::PartiallyExecuted);
    EXPECT_EQ(incomingSelfBuy->getQty(), static_cast<Quantity>(6));
    EXPECT_TRUE(orderBook.doesOrderExist(incomingSelfBuyID));
}

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_SellPartlyFillsAgainstOtherBuyThenReachesSelfBuy_CancelsSelfAndRestsRemainder) {
    OwnerID sameOwnerID = 1;
    OwnerID otherOwnerID = 2;
    OrderID restingOtherBuyID = 1;
    OrderID restingSelfBuyID = 2;
    OrderID incomingSelfSellID = 3;
    NewOrderRequest restingOtherBuyRequest = newOrderRequestHelper(restingOtherBuyID, otherOwnerID, 100, 4, Side::Buy, OrderType::Limit, 1000);
    NewOrderRequest restingSelfBuyRequest = newOrderRequestHelper(restingSelfBuyID, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfSellRequest = newOrderRequestHelper(incomingSelfSellID, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1002);
    OrderPtr restingOtherBuy = engine.submit(restingOtherBuyRequest).order;
    OrderPtr restingSelfBuy = engine.submit(restingSelfBuyRequest).order;

    SubmitResult result = engine.submit(incomingSelfSellRequest);

    OrderPtr incomingSelfSell = result.order;
    EXPECT_EQ(result.reason, RejectionReason::None);
    EXPECT_EQ(restingOtherBuy->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(restingOtherBuy->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(restingOtherBuyID));
    EXPECT_EQ(restingSelfBuy->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(restingSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(restingSelfBuyID));
    EXPECT_EQ(incomingSelfSell->getStatus(), OrderStatus::PartiallyExecuted);
    EXPECT_EQ(incomingSelfSell->getQty(), static_cast<Quantity>(6));
    EXPECT_TRUE(orderBook.doesOrderExist(incomingSelfSellID));
}

// =====================================================================
// Limit order self-trade across price levels
// =====================================================================

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_BuyFullyFilledBeforeReachingDeeperSelfSell_LeavesSelfSellResting) {
    OwnerID sameOwnerID = 1;
    OwnerID otherOwnerID = 2;
    OrderID restingOtherSellID = 1;
    OrderID restingSelfSellID = 2;
    OrderID incomingSelfBuyID = 3;
    NewOrderRequest restingOtherSellRequest = newOrderRequestHelper(restingOtherSellID, otherOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1000);
    NewOrderRequest restingSelfSellRequest = newOrderRequestHelper(restingSelfSellID, sameOwnerID, 101, 10, Side::Sell, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfBuyRequest = newOrderRequestHelper(incomingSelfBuyID, sameOwnerID, 101, 10, Side::Buy, OrderType::Limit, 1002);
    OrderPtr restingOtherSell = engine.submit(restingOtherSellRequest).order;
    OrderPtr restingSelfSell = engine.submit(restingSelfSellRequest).order;

    SubmitResult result = engine.submit(incomingSelfBuyRequest);

    OrderPtr incomingSelfBuy = result.order;
    EXPECT_EQ(result.reason, RejectionReason::None);
    EXPECT_EQ(restingOtherSell->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(restingOtherSell->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(restingOtherSellID));
    EXPECT_EQ(restingSelfSell->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(restingSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(restingSelfSellID));
    EXPECT_EQ(incomingSelfBuy->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(incomingSelfBuy->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfBuyID));
}

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_SellFullyFilledBeforeReachingDeeperSelfBuy_LeavesSelfBuyResting) {
    OwnerID sameOwnerID = 1;
    OwnerID otherOwnerID = 2;
    OrderID restingOtherBuyID = 1;
    OrderID restingSelfBuyID = 2;
    OrderID incomingSelfSellID = 3;
    NewOrderRequest restingOtherBuyRequest = newOrderRequestHelper(restingOtherBuyID, otherOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1000);
    NewOrderRequest restingSelfBuyRequest = newOrderRequestHelper(restingSelfBuyID, sameOwnerID, 99, 10, Side::Buy, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfSellRequest = newOrderRequestHelper(incomingSelfSellID, sameOwnerID, 99, 10, Side::Sell, OrderType::Limit, 1002);
    OrderPtr restingOtherBuy = engine.submit(restingOtherBuyRequest).order;
    OrderPtr restingSelfBuy = engine.submit(restingSelfBuyRequest).order;

    SubmitResult result = engine.submit(incomingSelfSellRequest);

    OrderPtr incomingSelfSell = result.order;
    EXPECT_EQ(result.reason, RejectionReason::None);
    EXPECT_EQ(restingOtherBuy->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(restingOtherBuy->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(restingOtherBuyID));
    EXPECT_EQ(restingSelfBuy->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(restingSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(restingSelfBuyID));
    EXPECT_EQ(incomingSelfSell->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(incomingSelfSell->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfSellID));
}

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_BuyAgainstSelfSellAtBestPriceAndOtherSellDeeper_CancelsSelfAndFillsOtherAtDeeperPrice) {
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
    EXPECT_EQ(result.reason, RejectionReason::None);
    EXPECT_EQ(restingSelfSell->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(restingSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(restingSelfSellID));
    EXPECT_EQ(restingOtherSell->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(restingOtherSell->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(restingOtherSellID));
    EXPECT_EQ(incomingSelfBuy->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(incomingSelfBuy->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfBuyID));
}

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_SellAgainstSelfBuyAtBestPriceAndOtherBuyDeeper_CancelsSelfAndFillsOtherAtDeeperPrice) {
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
    EXPECT_EQ(result.reason, RejectionReason::None);
    EXPECT_EQ(restingSelfBuy->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(restingSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(restingSelfBuyID));
    EXPECT_EQ(restingOtherBuy->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(restingOtherBuy->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(restingOtherBuyID));
    EXPECT_EQ(incomingSelfSell->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(incomingSelfSell->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfSellID));
}

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_BuyCancelsSelfSellThenFillsSmallerOtherSellAtNextLevel_RestsRemainder) {
    OwnerID sameOwnerID = 1;
    OwnerID otherOwnerID = 2;
    OrderID restingSelfSellID = 1;
    OrderID restingOtherSellID = 2;
    OrderID incomingSelfBuyID = 3;
    NewOrderRequest restingSelfSellRequest = newOrderRequestHelper(restingSelfSellID, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1000);
    NewOrderRequest restingOtherSellRequest = newOrderRequestHelper(restingOtherSellID, otherOwnerID, 101, 4, Side::Sell, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfBuyRequest = newOrderRequestHelper(incomingSelfBuyID, sameOwnerID, 101, 10, Side::Buy, OrderType::Limit, 1002);
    OrderPtr restingSelfSell = engine.submit(restingSelfSellRequest).order;
    OrderPtr restingOtherSell = engine.submit(restingOtherSellRequest).order;

    SubmitResult result = engine.submit(incomingSelfBuyRequest);

    OrderPtr incomingSelfBuy = result.order;
    EXPECT_EQ(result.reason, RejectionReason::None);
    EXPECT_EQ(restingSelfSell->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(restingSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(restingSelfSellID));
    EXPECT_EQ(restingOtherSell->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(restingOtherSell->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(restingOtherSellID));
    EXPECT_EQ(incomingSelfBuy->getStatus(), OrderStatus::PartiallyExecuted);
    EXPECT_EQ(incomingSelfBuy->getQty(), static_cast<Quantity>(6));
    EXPECT_TRUE(orderBook.doesOrderExist(incomingSelfBuyID));
}

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_SellCancelsSelfBuyThenFillsSmallerOtherBuyAtNextLevel_RestsRemainder) {
    OwnerID sameOwnerID = 1;
    OwnerID otherOwnerID = 2;
    OrderID restingSelfBuyID = 1;
    OrderID restingOtherBuyID = 2;
    OrderID incomingSelfSellID = 3;
    NewOrderRequest restingSelfBuyRequest = newOrderRequestHelper(restingSelfBuyID, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1000);
    NewOrderRequest restingOtherBuyRequest = newOrderRequestHelper(restingOtherBuyID, otherOwnerID, 99, 4, Side::Buy, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfSellRequest = newOrderRequestHelper(incomingSelfSellID, sameOwnerID, 99, 10, Side::Sell, OrderType::Limit, 1002);
    OrderPtr restingSelfBuy = engine.submit(restingSelfBuyRequest).order;
    OrderPtr restingOtherBuy = engine.submit(restingOtherBuyRequest).order;

    SubmitResult result = engine.submit(incomingSelfSellRequest);

    OrderPtr incomingSelfSell = result.order;
    EXPECT_EQ(result.reason, RejectionReason::None);
    EXPECT_EQ(restingSelfBuy->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(restingSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(restingSelfBuyID));
    EXPECT_EQ(restingOtherBuy->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(restingOtherBuy->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(restingOtherBuyID));
    EXPECT_EQ(incomingSelfSell->getStatus(), OrderStatus::PartiallyExecuted);
    EXPECT_EQ(incomingSelfSell->getQty(), static_cast<Quantity>(6));
    EXPECT_TRUE(orderBook.doesOrderExist(incomingSelfSellID));
}

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_BuyPricedBelowSelfSell_FillsOtherSellAndRestsRemainder) {
    OwnerID sameOwnerID = 1;
    OwnerID otherOwnerID = 2;
    OrderID restingOtherSellID = 1;
    OrderID restingSelfSellID = 2;
    OrderID incomingSelfBuyID = 3;
    NewOrderRequest restingOtherSellRequest = newOrderRequestHelper(restingOtherSellID, otherOwnerID, 100, 4, Side::Sell, OrderType::Limit, 1000);
    NewOrderRequest restingSelfSellRequest = newOrderRequestHelper(restingSelfSellID, sameOwnerID, 101, 10, Side::Sell, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfBuyRequest = newOrderRequestHelper(incomingSelfBuyID, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1002);
    OrderPtr restingOtherSell = engine.submit(restingOtherSellRequest).order;
    OrderPtr restingSelfSell = engine.submit(restingSelfSellRequest).order;

    SubmitResult result = engine.submit(incomingSelfBuyRequest);

    OrderPtr incomingSelfBuy = result.order;
    EXPECT_EQ(result.reason, RejectionReason::None);
    EXPECT_EQ(restingOtherSell->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(restingOtherSell->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(restingOtherSellID));
    EXPECT_EQ(restingSelfSell->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(restingSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(restingSelfSellID));
    EXPECT_EQ(incomingSelfBuy->getStatus(), OrderStatus::PartiallyExecuted);
    EXPECT_EQ(incomingSelfBuy->getQty(), static_cast<Quantity>(6));
    EXPECT_TRUE(orderBook.doesOrderExist(incomingSelfBuyID));
}

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_SellPricedAboveSelfBuy_FillsOtherBuyAndRestsRemainder) {
    OwnerID sameOwnerID = 1;
    OwnerID otherOwnerID = 2;
    OrderID restingOtherBuyID = 1;
    OrderID restingSelfBuyID = 2;
    OrderID incomingSelfSellID = 3;
    NewOrderRequest restingOtherBuyRequest = newOrderRequestHelper(restingOtherBuyID, otherOwnerID, 100, 4, Side::Buy, OrderType::Limit, 1000);
    NewOrderRequest restingSelfBuyRequest = newOrderRequestHelper(restingSelfBuyID, sameOwnerID, 99, 10, Side::Buy, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfSellRequest = newOrderRequestHelper(incomingSelfSellID, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1002);
    OrderPtr restingOtherBuy = engine.submit(restingOtherBuyRequest).order;
    OrderPtr restingSelfBuy = engine.submit(restingSelfBuyRequest).order;

    SubmitResult result = engine.submit(incomingSelfSellRequest);

    OrderPtr incomingSelfSell = result.order;
    EXPECT_EQ(result.reason, RejectionReason::None);
    EXPECT_EQ(restingOtherBuy->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(restingOtherBuy->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(restingOtherBuyID));
    EXPECT_EQ(restingSelfBuy->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(restingSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(restingSelfBuyID));
    EXPECT_EQ(incomingSelfSell->getStatus(), OrderStatus::PartiallyExecuted);
    EXPECT_EQ(incomingSelfSell->getQty(), static_cast<Quantity>(6));
    EXPECT_TRUE(orderBook.doesOrderExist(incomingSelfSellID));
}

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_BuyReachesSelfSellsAtTwoLevels_CancelsBothAndRestsIncoming) {
    OwnerID sameOwnerID = 1;
    OrderID betterSelfSellID = 1;
    OrderID worseSelfSellID = 2;
    OrderID incomingSelfBuyID = 3;
    NewOrderRequest betterSelfSellRequest = newOrderRequestHelper(betterSelfSellID, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1000);
    NewOrderRequest worseSelfSellRequest = newOrderRequestHelper(worseSelfSellID, sameOwnerID, 101, 10, Side::Sell, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfBuyRequest = newOrderRequestHelper(incomingSelfBuyID, sameOwnerID, 101, 10, Side::Buy, OrderType::Limit, 1002);
    OrderPtr betterSelfSell = engine.submit(betterSelfSellRequest).order;
    OrderPtr worseSelfSell = engine.submit(worseSelfSellRequest).order;

    SubmitResult result = engine.submit(incomingSelfBuyRequest);

    OrderPtr incomingSelfBuy = result.order;
    EXPECT_EQ(result.reason, RejectionReason::None);
    EXPECT_EQ(betterSelfSell->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(betterSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(betterSelfSellID));
    EXPECT_EQ(worseSelfSell->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(worseSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(worseSelfSellID));
    EXPECT_EQ(incomingSelfBuy->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(incomingSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(incomingSelfBuyID));
}

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_SellReachesSelfBuysAtTwoLevels_CancelsBothAndRestsIncoming) {
    OwnerID sameOwnerID = 1;
    OrderID betterSelfBuyID = 1;
    OrderID worseSelfBuyID = 2;
    OrderID incomingSelfSellID = 3;
    NewOrderRequest betterSelfBuyRequest = newOrderRequestHelper(betterSelfBuyID, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1000);
    NewOrderRequest worseSelfBuyRequest = newOrderRequestHelper(worseSelfBuyID, sameOwnerID, 99, 10, Side::Buy, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfSellRequest = newOrderRequestHelper(incomingSelfSellID, sameOwnerID, 99, 10, Side::Sell, OrderType::Limit, 1002);
    OrderPtr betterSelfBuy = engine.submit(betterSelfBuyRequest).order;
    OrderPtr worseSelfBuy = engine.submit(worseSelfBuyRequest).order;

    SubmitResult result = engine.submit(incomingSelfSellRequest);

    OrderPtr incomingSelfSell = result.order;
    EXPECT_EQ(result.reason, RejectionReason::None);
    EXPECT_EQ(betterSelfBuy->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(betterSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(betterSelfBuyID));
    EXPECT_EQ(worseSelfBuy->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(worseSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(worseSelfBuyID));
    EXPECT_EQ(incomingSelfSell->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(incomingSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(incomingSelfSellID));
}

// =====================================================================
// Market order self-trade
// =====================================================================

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_MarketBuyAgainstRestingSelfSell_CancelsRestingAndDiscardsIncoming) {
    OwnerID sameOwnerID = 1;
    OrderID restingSelfSellID = 1;
    OrderID incomingSelfBuyID = 2;
    NewOrderRequest restingSelfSellRequest = newOrderRequestHelper(restingSelfSellID, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1000);
    NewOrderRequest incomingSelfBuyRequest = newOrderRequestHelper(incomingSelfBuyID, sameOwnerID, 0, 10, Side::Buy, OrderType::Market, 1001);
    OrderPtr restingSelfSell = engine.submit(restingSelfSellRequest).order;

    SubmitResult result = engine.submit(incomingSelfBuyRequest);

    OrderPtr incomingSelfBuy = result.order;
    EXPECT_EQ(result.reason, RejectionReason::None);
    EXPECT_EQ(restingSelfSell->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(restingSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(restingSelfSellID));
    EXPECT_EQ(incomingSelfBuy->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(incomingSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfBuyID));
}

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_MarketSellAgainstRestingSelfBuy_CancelsRestingAndDiscardsIncoming) {
    OwnerID sameOwnerID = 1;
    OrderID restingSelfBuyID = 1;
    OrderID incomingSelfSellID = 2;
    NewOrderRequest restingSelfBuyRequest = newOrderRequestHelper(restingSelfBuyID, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1000);
    NewOrderRequest incomingSelfSellRequest = newOrderRequestHelper(incomingSelfSellID, sameOwnerID, 0, 10, Side::Sell, OrderType::Market, 1001);
    OrderPtr restingSelfBuy = engine.submit(restingSelfBuyRequest).order;

    SubmitResult result = engine.submit(incomingSelfSellRequest);

    OrderPtr incomingSelfSell = result.order;
    EXPECT_EQ(result.reason, RejectionReason::None);
    EXPECT_EQ(restingSelfBuy->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(restingSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(restingSelfBuyID));
    EXPECT_EQ(incomingSelfSell->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(incomingSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfSellID));
}

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_MarketBuyFullyFillsAgainstOtherSellBeforeReachingSelfSell_LeavesSelfSellUntouched) {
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
    EXPECT_EQ(restingOtherSell->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(restingOtherSell->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(restingOtherSellID));
    EXPECT_EQ(restingSelfSell->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(restingSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(restingSelfSellID));
    EXPECT_EQ(incomingSelfBuy->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(incomingSelfBuy->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfBuyID));
}

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_MarketSellFullyFillsAgainstOtherBuyBeforeReachingSelfBuy_LeavesSelfBuyUntouched) {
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
    EXPECT_EQ(restingOtherBuy->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(restingOtherBuy->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(restingOtherBuyID));
    EXPECT_EQ(restingSelfBuy->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(restingSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(restingSelfBuyID));
    EXPECT_EQ(incomingSelfSell->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(incomingSelfSell->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfSellID));
}

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_MarketBuyAgainstSelfSellThenOtherSell_CancelsSelfAndFillsOther) {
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
    EXPECT_EQ(result.reason, RejectionReason::None);
    EXPECT_EQ(restingSelfSell->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(restingSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(restingSelfSellID));
    EXPECT_EQ(restingOtherSell->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(restingOtherSell->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(restingOtherSellID));
    EXPECT_EQ(incomingSelfBuy->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(incomingSelfBuy->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfBuyID));
}

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_MarketSellAgainstSelfBuyThenOtherBuy_CancelsSelfAndFillsOther) {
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
    EXPECT_EQ(result.reason, RejectionReason::None);
    EXPECT_EQ(restingSelfBuy->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(restingSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(restingSelfBuyID));
    EXPECT_EQ(restingOtherBuy->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(restingOtherBuy->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(restingOtherBuyID));
    EXPECT_EQ(incomingSelfSell->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(incomingSelfSell->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfSellID));
}

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_MarketBuyAcrossOtherSellThenSelfSellThenOtherSell_CancelsSelfAndFillsBothOthers) {
    OwnerID sameOwnerID = 1;
    OwnerID otherOwnerID = 2;
    OrderID firstOtherSellID = 1;
    OrderID restingSelfSellID = 2;
    OrderID secondOtherSellID = 3;
    OrderID incomingSelfBuyID = 4;
    NewOrderRequest firstOtherSellRequest = newOrderRequestHelper(firstOtherSellID, otherOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1000);
    NewOrderRequest restingSelfSellRequest = newOrderRequestHelper(restingSelfSellID, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1001);
    NewOrderRequest secondOtherSellRequest = newOrderRequestHelper(secondOtherSellID, otherOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1002);
    NewOrderRequest incomingSelfBuyRequest = newOrderRequestHelper(incomingSelfBuyID, sameOwnerID, 0, 20, Side::Buy, OrderType::Market, 1003);
    OrderPtr firstOtherSell = engine.submit(firstOtherSellRequest).order;
    OrderPtr restingSelfSell = engine.submit(restingSelfSellRequest).order;
    OrderPtr secondOtherSell = engine.submit(secondOtherSellRequest).order;

    SubmitResult result = engine.submit(incomingSelfBuyRequest);

    OrderPtr incomingSelfBuy = result.order;
    EXPECT_EQ(result.reason, RejectionReason::None);
    EXPECT_EQ(firstOtherSell->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(firstOtherSell->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(firstOtherSellID));
    EXPECT_EQ(restingSelfSell->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(restingSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(restingSelfSellID));
    EXPECT_EQ(secondOtherSell->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(secondOtherSell->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(secondOtherSellID));
    EXPECT_EQ(incomingSelfBuy->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(incomingSelfBuy->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfBuyID));
}

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_MarketSellAcrossOtherBuyThenSelfBuyThenOtherBuy_CancelsSelfAndFillsBothOthers) {
    OwnerID sameOwnerID = 1;
    OwnerID otherOwnerID = 2;
    OrderID firstOtherBuyID = 1;
    OrderID restingSelfBuyID = 2;
    OrderID secondOtherBuyID = 3;
    OrderID incomingSelfSellID = 4;
    NewOrderRequest firstOtherBuyRequest = newOrderRequestHelper(firstOtherBuyID, otherOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1000);
    NewOrderRequest restingSelfBuyRequest = newOrderRequestHelper(restingSelfBuyID, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1001);
    NewOrderRequest secondOtherBuyRequest = newOrderRequestHelper(secondOtherBuyID, otherOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1002);
    NewOrderRequest incomingSelfSellRequest = newOrderRequestHelper(incomingSelfSellID, sameOwnerID, 0, 20, Side::Sell, OrderType::Market, 1003);
    OrderPtr firstOtherBuy = engine.submit(firstOtherBuyRequest).order;
    OrderPtr restingSelfBuy = engine.submit(restingSelfBuyRequest).order;
    OrderPtr secondOtherBuy = engine.submit(secondOtherBuyRequest).order;

    SubmitResult result = engine.submit(incomingSelfSellRequest);

    OrderPtr incomingSelfSell = result.order;
    EXPECT_EQ(result.reason, RejectionReason::None);
    EXPECT_EQ(firstOtherBuy->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(firstOtherBuy->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(firstOtherBuyID));
    EXPECT_EQ(restingSelfBuy->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(restingSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(restingSelfBuyID));
    EXPECT_EQ(secondOtherBuy->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(secondOtherBuy->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(secondOtherBuyID));
    EXPECT_EQ(incomingSelfSell->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(incomingSelfSell->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfSellID));
}

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_MarketBuyAgainstMultipleSelfSells_CancelsAllAndDiscardsIncoming) {
    OwnerID sameOwnerID = 1;
    OrderID firstSelfSellID = 1;
    OrderID secondSelfSellID = 2;
    OrderID incomingSelfBuyID = 3;
    NewOrderRequest firstSelfSellRequest = newOrderRequestHelper(firstSelfSellID, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1000);
    NewOrderRequest secondSelfSellRequest = newOrderRequestHelper(secondSelfSellID, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfBuyRequest = newOrderRequestHelper(incomingSelfBuyID, sameOwnerID, 0, 10, Side::Buy, OrderType::Market, 1002);
    OrderPtr firstSelfSell = engine.submit(firstSelfSellRequest).order;
    OrderPtr secondSelfSell = engine.submit(secondSelfSellRequest).order;

    SubmitResult result = engine.submit(incomingSelfBuyRequest);

    OrderPtr incomingSelfBuy = result.order;
    EXPECT_EQ(result.reason, RejectionReason::None);
    EXPECT_EQ(firstSelfSell->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(firstSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(firstSelfSellID));
    EXPECT_EQ(secondSelfSell->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(secondSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(secondSelfSellID));
    EXPECT_EQ(incomingSelfBuy->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(incomingSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfBuyID));
}

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_MarketSellAgainstMultipleSelfBuys_CancelsAllAndDiscardsIncoming) {
    OwnerID sameOwnerID = 1;
    OrderID firstSelfBuyID = 1;
    OrderID secondSelfBuyID = 2;
    OrderID incomingSelfSellID = 3;
    NewOrderRequest firstSelfBuyRequest = newOrderRequestHelper(firstSelfBuyID, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1000);
    NewOrderRequest secondSelfBuyRequest = newOrderRequestHelper(secondSelfBuyID, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfSellRequest = newOrderRequestHelper(incomingSelfSellID, sameOwnerID, 0, 10, Side::Sell, OrderType::Market, 1002);
    OrderPtr firstSelfBuy = engine.submit(firstSelfBuyRequest).order;
    OrderPtr secondSelfBuy = engine.submit(secondSelfBuyRequest).order;

    SubmitResult result = engine.submit(incomingSelfSellRequest);

    OrderPtr incomingSelfSell = result.order;
    EXPECT_EQ(result.reason, RejectionReason::None);
    EXPECT_EQ(firstSelfBuy->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(firstSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(firstSelfBuyID));
    EXPECT_EQ(secondSelfBuy->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(secondSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(secondSelfBuyID));
    EXPECT_EQ(incomingSelfSell->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(incomingSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfSellID));
}

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_MarketBuyPartlyFillsAgainstOtherSellThenReachesSelfSell_CancelsSelfAndDiscardsRemainder) {
    OwnerID sameOwnerID = 1;
    OwnerID otherOwnerID = 2;
    OrderID restingOtherSellID = 1;
    OrderID restingSelfSellID = 2;
    OrderID incomingSelfBuyID = 3;
    NewOrderRequest restingOtherSellRequest = newOrderRequestHelper(restingOtherSellID, otherOwnerID, 100, 4, Side::Sell, OrderType::Limit, 1000);
    NewOrderRequest restingSelfSellRequest = newOrderRequestHelper(restingSelfSellID, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfBuyRequest = newOrderRequestHelper(incomingSelfBuyID, sameOwnerID, 0, 10, Side::Buy, OrderType::Market, 1002);
    OrderPtr restingOtherSell = engine.submit(restingOtherSellRequest).order;
    OrderPtr restingSelfSell = engine.submit(restingSelfSellRequest).order;

    SubmitResult result = engine.submit(incomingSelfBuyRequest);

    OrderPtr incomingSelfBuy = result.order;
    EXPECT_EQ(result.reason, RejectionReason::None);
    EXPECT_EQ(restingOtherSell->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(restingOtherSell->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(restingOtherSellID));
    EXPECT_EQ(restingSelfSell->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(restingSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(restingSelfSellID));
    EXPECT_EQ(incomingSelfBuy->getStatus(), OrderStatus::CancelledAfterPartialExecution);
    EXPECT_EQ(incomingSelfBuy->getQty(), static_cast<Quantity>(6));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfBuyID));
}

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_MarketSellPartlyFillsAgainstOtherBuyThenReachesSelfBuy_CancelsSelfAndDiscardsRemainder) {
    OwnerID sameOwnerID = 1;
    OwnerID otherOwnerID = 2;
    OrderID restingOtherBuyID = 1;
    OrderID restingSelfBuyID = 2;
    OrderID incomingSelfSellID = 3;
    NewOrderRequest restingOtherBuyRequest = newOrderRequestHelper(restingOtherBuyID, otherOwnerID, 100, 4, Side::Buy, OrderType::Limit, 1000);
    NewOrderRequest restingSelfBuyRequest = newOrderRequestHelper(restingSelfBuyID, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfSellRequest = newOrderRequestHelper(incomingSelfSellID, sameOwnerID, 0, 10, Side::Sell, OrderType::Market, 1002);
    OrderPtr restingOtherBuy = engine.submit(restingOtherBuyRequest).order;
    OrderPtr restingSelfBuy = engine.submit(restingSelfBuyRequest).order;

    SubmitResult result = engine.submit(incomingSelfSellRequest);

    OrderPtr incomingSelfSell = result.order;
    EXPECT_EQ(result.reason, RejectionReason::None);
    EXPECT_EQ(restingOtherBuy->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(restingOtherBuy->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(restingOtherBuyID));
    EXPECT_EQ(restingSelfBuy->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(restingSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(restingSelfBuyID));
    EXPECT_EQ(incomingSelfSell->getStatus(), OrderStatus::CancelledAfterPartialExecution);
    EXPECT_EQ(incomingSelfSell->getQty(), static_cast<Quantity>(6));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfSellID));
}

// =====================================================================
// Market order self-trade across price levels
// =====================================================================

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_MarketBuyFullyFilledBeforeReachingDeeperSelfSell_LeavesSelfSellResting) {
    OwnerID sameOwnerID = 1;
    OwnerID otherOwnerID = 2;
    OrderID restingOtherSellID = 1;
    OrderID restingSelfSellID = 2;
    OrderID incomingSelfBuyID = 3;
    NewOrderRequest restingOtherSellRequest = newOrderRequestHelper(restingOtherSellID, otherOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1000);
    NewOrderRequest restingSelfSellRequest = newOrderRequestHelper(restingSelfSellID, sameOwnerID, 101, 10, Side::Sell, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfBuyRequest = newOrderRequestHelper(incomingSelfBuyID, sameOwnerID, 0, 10, Side::Buy, OrderType::Market, 1002);
    OrderPtr restingOtherSell = engine.submit(restingOtherSellRequest).order;
    OrderPtr restingSelfSell = engine.submit(restingSelfSellRequest).order;

    SubmitResult result = engine.submit(incomingSelfBuyRequest);

    OrderPtr incomingSelfBuy = result.order;
    EXPECT_EQ(result.reason, RejectionReason::None);
    EXPECT_EQ(restingOtherSell->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(restingOtherSell->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(restingOtherSellID));
    EXPECT_EQ(restingSelfSell->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(restingSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(restingSelfSellID));
    EXPECT_EQ(incomingSelfBuy->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(incomingSelfBuy->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfBuyID));
}

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_MarketSellFullyFilledBeforeReachingDeeperSelfBuy_LeavesSelfBuyResting) {
    OwnerID sameOwnerID = 1;
    OwnerID otherOwnerID = 2;
    OrderID restingOtherBuyID = 1;
    OrderID restingSelfBuyID = 2;
    OrderID incomingSelfSellID = 3;
    NewOrderRequest restingOtherBuyRequest = newOrderRequestHelper(restingOtherBuyID, otherOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1000);
    NewOrderRequest restingSelfBuyRequest = newOrderRequestHelper(restingSelfBuyID, sameOwnerID, 99, 10, Side::Buy, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfSellRequest = newOrderRequestHelper(incomingSelfSellID, sameOwnerID, 0, 10, Side::Sell, OrderType::Market, 1002);
    OrderPtr restingOtherBuy = engine.submit(restingOtherBuyRequest).order;
    OrderPtr restingSelfBuy = engine.submit(restingSelfBuyRequest).order;

    SubmitResult result = engine.submit(incomingSelfSellRequest);

    OrderPtr incomingSelfSell = result.order;
    EXPECT_EQ(result.reason, RejectionReason::None);
    EXPECT_EQ(restingOtherBuy->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(restingOtherBuy->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(restingOtherBuyID));
    EXPECT_EQ(restingSelfBuy->getStatus(), OrderStatus::Pending);
    EXPECT_EQ(restingSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_TRUE(orderBook.doesOrderExist(restingSelfBuyID));
    EXPECT_EQ(incomingSelfSell->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(incomingSelfSell->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfSellID));
}

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_MarketBuyAgainstSelfSellAtBestPriceAndOtherSellDeeper_CancelsSelfAndFillsOtherAtDeeperPrice) {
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
    EXPECT_EQ(result.reason, RejectionReason::None);
    EXPECT_EQ(restingSelfSell->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(restingSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(restingSelfSellID));
    EXPECT_EQ(restingOtherSell->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(restingOtherSell->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(restingOtherSellID));
    EXPECT_EQ(incomingSelfBuy->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(incomingSelfBuy->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfBuyID));
}

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_MarketSellAgainstSelfBuyAtBestPriceAndOtherBuyDeeper_CancelsSelfAndFillsOtherAtDeeperPrice) {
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
    EXPECT_EQ(result.reason, RejectionReason::None);
    EXPECT_EQ(restingSelfBuy->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(restingSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(restingSelfBuyID));
    EXPECT_EQ(restingOtherBuy->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(restingOtherBuy->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(restingOtherBuyID));
    EXPECT_EQ(incomingSelfSell->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(incomingSelfSell->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfSellID));
}

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_MarketBuyCancelsSelfSellThenFillsSmallerOtherSellAtNextLevel_DiscardsRemainder) {
    OwnerID sameOwnerID = 1;
    OwnerID otherOwnerID = 2;
    OrderID restingSelfSellID = 1;
    OrderID restingOtherSellID = 2;
    OrderID incomingSelfBuyID = 3;
    NewOrderRequest restingSelfSellRequest = newOrderRequestHelper(restingSelfSellID, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1000);
    NewOrderRequest restingOtherSellRequest = newOrderRequestHelper(restingOtherSellID, otherOwnerID, 101, 4, Side::Sell, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfBuyRequest = newOrderRequestHelper(incomingSelfBuyID, sameOwnerID, 0, 10, Side::Buy, OrderType::Market, 1002);
    OrderPtr restingSelfSell = engine.submit(restingSelfSellRequest).order;
    OrderPtr restingOtherSell = engine.submit(restingOtherSellRequest).order;

    SubmitResult result = engine.submit(incomingSelfBuyRequest);

    OrderPtr incomingSelfBuy = result.order;
    EXPECT_EQ(result.reason, RejectionReason::None);
    EXPECT_EQ(restingSelfSell->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(restingSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(restingSelfSellID));
    EXPECT_EQ(restingOtherSell->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(restingOtherSell->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(restingOtherSellID));
    EXPECT_EQ(incomingSelfBuy->getStatus(), OrderStatus::CancelledAfterPartialExecution);
    EXPECT_EQ(incomingSelfBuy->getQty(), static_cast<Quantity>(6));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfBuyID));
}

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_MarketSellCancelsSelfBuyThenFillsSmallerOtherBuyAtNextLevel_DiscardsRemainder) {
    OwnerID sameOwnerID = 1;
    OwnerID otherOwnerID = 2;
    OrderID restingSelfBuyID = 1;
    OrderID restingOtherBuyID = 2;
    OrderID incomingSelfSellID = 3;
    NewOrderRequest restingSelfBuyRequest = newOrderRequestHelper(restingSelfBuyID, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1000);
    NewOrderRequest restingOtherBuyRequest = newOrderRequestHelper(restingOtherBuyID, otherOwnerID, 99, 4, Side::Buy, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfSellRequest = newOrderRequestHelper(incomingSelfSellID, sameOwnerID, 0, 10, Side::Sell, OrderType::Market, 1002);
    OrderPtr restingSelfBuy = engine.submit(restingSelfBuyRequest).order;
    OrderPtr restingOtherBuy = engine.submit(restingOtherBuyRequest).order;

    SubmitResult result = engine.submit(incomingSelfSellRequest);

    OrderPtr incomingSelfSell = result.order;
    EXPECT_EQ(result.reason, RejectionReason::None);
    EXPECT_EQ(restingSelfBuy->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(restingSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(restingSelfBuyID));
    EXPECT_EQ(restingOtherBuy->getStatus(), OrderStatus::Executed);
    EXPECT_EQ(restingOtherBuy->getQty(), static_cast<Quantity>(0));
    EXPECT_FALSE(orderBook.doesOrderExist(restingOtherBuyID));
    EXPECT_EQ(incomingSelfSell->getStatus(), OrderStatus::CancelledAfterPartialExecution);
    EXPECT_EQ(incomingSelfSell->getQty(), static_cast<Quantity>(6));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfSellID));
}

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_MarketBuyReachesSelfSellsAtTwoLevels_CancelsBothAndDiscardsIncoming) {
    OwnerID sameOwnerID = 1;
    OrderID betterSelfSellID = 1;
    OrderID worseSelfSellID = 2;
    OrderID incomingSelfBuyID = 3;
    NewOrderRequest betterSelfSellRequest = newOrderRequestHelper(betterSelfSellID, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1000);
    NewOrderRequest worseSelfSellRequest = newOrderRequestHelper(worseSelfSellID, sameOwnerID, 101, 10, Side::Sell, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfBuyRequest = newOrderRequestHelper(incomingSelfBuyID, sameOwnerID, 0, 10, Side::Buy, OrderType::Market, 1002);
    OrderPtr betterSelfSell = engine.submit(betterSelfSellRequest).order;
    OrderPtr worseSelfSell = engine.submit(worseSelfSellRequest).order;

    SubmitResult result = engine.submit(incomingSelfBuyRequest);

    OrderPtr incomingSelfBuy = result.order;
    EXPECT_EQ(result.reason, RejectionReason::None);
    EXPECT_EQ(betterSelfSell->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(betterSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(betterSelfSellID));
    EXPECT_EQ(worseSelfSell->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(worseSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(worseSelfSellID));
    EXPECT_EQ(incomingSelfBuy->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(incomingSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfBuyID));
}

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_MarketSellReachesSelfBuysAtTwoLevels_CancelsBothAndDiscardsIncoming) {
    OwnerID sameOwnerID = 1;
    OrderID betterSelfBuyID = 1;
    OrderID worseSelfBuyID = 2;
    OrderID incomingSelfSellID = 3;
    NewOrderRequest betterSelfBuyRequest = newOrderRequestHelper(betterSelfBuyID, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1000);
    NewOrderRequest worseSelfBuyRequest = newOrderRequestHelper(worseSelfBuyID, sameOwnerID, 99, 10, Side::Buy, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfSellRequest = newOrderRequestHelper(incomingSelfSellID, sameOwnerID, 0, 10, Side::Sell, OrderType::Market, 1002);
    OrderPtr betterSelfBuy = engine.submit(betterSelfBuyRequest).order;
    OrderPtr worseSelfBuy = engine.submit(worseSelfBuyRequest).order;

    SubmitResult result = engine.submit(incomingSelfSellRequest);

    OrderPtr incomingSelfSell = result.order;
    EXPECT_EQ(result.reason, RejectionReason::None);
    EXPECT_EQ(betterSelfBuy->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(betterSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(betterSelfBuyID));
    EXPECT_EQ(worseSelfBuy->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(worseSelfBuy->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(worseSelfBuyID));
    EXPECT_EQ(incomingSelfSell->getStatus(), OrderStatus::Cancelled);
    EXPECT_EQ(incomingSelfSell->getQty(), static_cast<Quantity>(10));
    EXPECT_FALSE(orderBook.doesOrderExist(incomingSelfSellID));
}

// =====================================================================
// Cancel count after a self-trade
// =====================================================================

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_BuyAgainstRestingSelfSell_CancelCountStaysZero) {
    OwnerID sameOwnerID = 1;
    NewOrderRequest restingSelfSellRequest = newOrderRequestHelper(1, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1000);
    NewOrderRequest incomingSelfBuyRequest = newOrderRequestHelper(2, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1001);
    engine.submit(restingSelfSellRequest);

    engine.submit(incomingSelfBuyRequest);

    EXPECT_EQ(orderBook.getOrderCancellationCount(), static_cast<Count>(0));
}

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_SellAgainstRestingSelfBuy_CancelCountStaysZero) {
    OwnerID sameOwnerID = 1;
    NewOrderRequest restingSelfBuyRequest = newOrderRequestHelper(1, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1000);
    NewOrderRequest incomingSelfSellRequest = newOrderRequestHelper(2, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1001);
    engine.submit(restingSelfBuyRequest);

    engine.submit(incomingSelfSellRequest);

    EXPECT_EQ(orderBook.getOrderCancellationCount(), static_cast<Count>(0));
}

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_MarketBuyAgainstRestingSelfSell_CancelCountStaysZero) {
    OwnerID sameOwnerID = 1;
    NewOrderRequest restingSelfSellRequest = newOrderRequestHelper(1, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1000);
    NewOrderRequest incomingSelfBuyRequest = newOrderRequestHelper(2, sameOwnerID, 0, 10, Side::Buy, OrderType::Market, 1001);
    engine.submit(restingSelfSellRequest);

    engine.submit(incomingSelfBuyRequest);

    EXPECT_EQ(orderBook.getOrderCancellationCount(), static_cast<Count>(0));
}

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_MarketSellAgainstRestingSelfBuy_CancelCountStaysZero) {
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

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_BuyAgainstRestingSelfSell_TradeCountAndVolumeStayZero) {
    OwnerID sameOwnerID = 1;
    NewOrderRequest restingSelfSellRequest = newOrderRequestHelper(1, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1000);
    NewOrderRequest incomingSelfBuyRequest = newOrderRequestHelper(2, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1001);
    engine.submit(restingSelfSellRequest);

    engine.submit(incomingSelfBuyRequest);

    EXPECT_EQ(orderBook.getTradeExecutionCount(), static_cast<Count>(0));
    EXPECT_EQ(orderBook.getTotalVolumeTraded(), static_cast<AggregateQuantity>(0));
}

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_SellAgainstRestingSelfBuy_TradeCountAndVolumeStayZero) {
    OwnerID sameOwnerID = 1;
    NewOrderRequest restingSelfBuyRequest = newOrderRequestHelper(1, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1000);
    NewOrderRequest incomingSelfSellRequest = newOrderRequestHelper(2, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1001);
    engine.submit(restingSelfBuyRequest);

    engine.submit(incomingSelfSellRequest);

    EXPECT_EQ(orderBook.getTradeExecutionCount(), static_cast<Count>(0));
    EXPECT_EQ(orderBook.getTotalVolumeTraded(), static_cast<AggregateQuantity>(0));
}

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_MarketBuyAgainstRestingSelfSell_TradeCountAndVolumeStayZero) {
    OwnerID sameOwnerID = 1;
    NewOrderRequest restingSelfSellRequest = newOrderRequestHelper(1, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1000);
    NewOrderRequest incomingSelfBuyRequest = newOrderRequestHelper(2, sameOwnerID, 0, 10, Side::Buy, OrderType::Market, 1001);
    engine.submit(restingSelfSellRequest);

    engine.submit(incomingSelfBuyRequest);

    EXPECT_EQ(orderBook.getTradeExecutionCount(), static_cast<Count>(0));
    EXPECT_EQ(orderBook.getTotalVolumeTraded(), static_cast<AggregateQuantity>(0));
}

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_MarketSellAgainstRestingSelfBuy_TradeCountAndVolumeStayZero) {
    OwnerID sameOwnerID = 1;
    NewOrderRequest restingSelfBuyRequest = newOrderRequestHelper(1, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1000);
    NewOrderRequest incomingSelfSellRequest = newOrderRequestHelper(2, sameOwnerID, 0, 10, Side::Sell, OrderType::Market, 1001);
    engine.submit(restingSelfBuyRequest);

    engine.submit(incomingSelfSellRequest);

    EXPECT_EQ(orderBook.getTradeExecutionCount(), static_cast<Count>(0));
    EXPECT_EQ(orderBook.getTotalVolumeTraded(), static_cast<AggregateQuantity>(0));
}

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_BuyAgainstSelfSellThenOtherSell_CountsOnlyTheFillWithTheOtherSell) {
    OwnerID sameOwnerID = 1;
    OwnerID otherOwnerID = 2;
    NewOrderRequest restingSelfSellRequest = newOrderRequestHelper(1, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1000);
    NewOrderRequest restingOtherSellRequest = newOrderRequestHelper(2, otherOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfBuyRequest = newOrderRequestHelper(3, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1002);
    engine.submit(restingSelfSellRequest);
    engine.submit(restingOtherSellRequest);

    engine.submit(incomingSelfBuyRequest);

    EXPECT_EQ(orderBook.getTradeExecutionCount(), static_cast<Count>(1));
    EXPECT_EQ(orderBook.getTotalVolumeTraded(), static_cast<AggregateQuantity>(10));
}

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_SellAgainstSelfBuyThenOtherBuy_CountsOnlyTheFillWithTheOtherBuy) {
    OwnerID sameOwnerID = 1;
    OwnerID otherOwnerID = 2;
    NewOrderRequest restingSelfBuyRequest = newOrderRequestHelper(1, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1000);
    NewOrderRequest restingOtherBuyRequest = newOrderRequestHelper(2, otherOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfSellRequest = newOrderRequestHelper(3, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1002);
    engine.submit(restingSelfBuyRequest);
    engine.submit(restingOtherBuyRequest);

    engine.submit(incomingSelfSellRequest);

    EXPECT_EQ(orderBook.getTradeExecutionCount(), static_cast<Count>(1));
    EXPECT_EQ(orderBook.getTotalVolumeTraded(), static_cast<AggregateQuantity>(10));
}

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_MarketBuyAgainstSelfSellThenOtherSell_CountsOnlyTheFillWithTheOtherSell) {
    OwnerID sameOwnerID = 1;
    OwnerID otherOwnerID = 2;
    NewOrderRequest restingSelfSellRequest = newOrderRequestHelper(1, sameOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1000);
    NewOrderRequest restingOtherSellRequest = newOrderRequestHelper(2, otherOwnerID, 100, 10, Side::Sell, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfBuyRequest = newOrderRequestHelper(3, sameOwnerID, 0, 10, Side::Buy, OrderType::Market, 1002);
    engine.submit(restingSelfSellRequest);
    engine.submit(restingOtherSellRequest);

    engine.submit(incomingSelfBuyRequest);

    EXPECT_EQ(orderBook.getTradeExecutionCount(), static_cast<Count>(1));
    EXPECT_EQ(orderBook.getTotalVolumeTraded(), static_cast<AggregateQuantity>(10));
}

TEST_F(MatchingEngineCancelRestingSTPTest, Submit_MarketSellAgainstSelfBuyThenOtherBuy_CountsOnlyTheFillWithTheOtherBuy) {
    OwnerID sameOwnerID = 1;
    OwnerID otherOwnerID = 2;
    NewOrderRequest restingSelfBuyRequest = newOrderRequestHelper(1, sameOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1000);
    NewOrderRequest restingOtherBuyRequest = newOrderRequestHelper(2, otherOwnerID, 100, 10, Side::Buy, OrderType::Limit, 1001);
    NewOrderRequest incomingSelfSellRequest = newOrderRequestHelper(3, sameOwnerID, 0, 10, Side::Sell, OrderType::Market, 1002);
    engine.submit(restingSelfBuyRequest);
    engine.submit(restingOtherBuyRequest);

    engine.submit(incomingSelfSellRequest);

    EXPECT_EQ(orderBook.getTradeExecutionCount(), static_cast<Count>(1));
    EXPECT_EQ(orderBook.getTotalVolumeTraded(), static_cast<AggregateQuantity>(10));
}
