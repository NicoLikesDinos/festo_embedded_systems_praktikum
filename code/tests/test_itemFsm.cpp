//#include "gtest/gtest.h"
//
//#include "../src/Events.h"
//#include "../src/Dispatcher.h"
//#include "../src/DispatcherClient.h"
//#include "../src/context/SensorContext.h"
//#include "../src/context/MotorContext.h"
//#include "../src/context/FlipperContext.h"
//#include "../src/context/ButtonContext.h"
//#include "../src/itemFsm/ItemFsmHandler.h"
//#include "../src/context/LightBarrierSlideContext.h"
//#include "../src/context/LightContext.h"
//
//class test_itemFSM : public ::testing::Test{
//public:
//	Actors* actors;
//	Dispatcher* dispatcher;
//    SensorContext* LB1Context;
//	SensorContext* LB2Context;
//	SensorContext* LB3Context;
//	SensorContext* LB4Context;
//	LightBarrierSlideContext* lightBarrierSlideContext;
//	LightContext* lightContext;
//	MotorContext* motorContext;
//	FlipperContext* flipperContext;
//	ButtonContext* buttonContext;
//	ItemFsmHandler* itemFsmHandler;
//	DispatcherClient* client;
//
//    void SetUp() override {
//		dispatcher = new Dispatcher();
//		actors = new Actors();
//		LB1Context = new SensorContext({LB1}, "LB1", ErrorPayload::Positions::LB1);
//		LB2Context = new SensorContext({LB2}, "LB2", ErrorPayload::Positions::LB2);
//		LB3Context = new SensorContext({LB3}, "LB3", ErrorPayload::Positions::LB3);
//		lightBarrierSlideContext = new LightBarrierSlideContext();
//		lightContext = new LightContext(actors);
//		motorContext = new MotorContext();
//		flipperContext = new FlipperContext(motorContext);
//		buttonContext = new ButtonContext();
//		client = new DispatcherClient();
//
//    }
//
//    void TearDown() override {
//        delete dispatcher;
//        delete actors;
//        delete LB1Context;
//        delete LB2Context;
//        delete LB3Context;
//        delete LB4Context;
//        delete lightBarrierSlideContext;
//        delete lightContext;
//        delete motorContext;
//        delete flipperContext;
//        delete buttonContext;
//        delete client;
//    }
//
//};
//
//TEST_F(test_itemFSM, Test1) {
//	uint16_t itemID = 1;
//	itemFsmHandler = new ItemFsmHandler(motorContext, itemID);
//	client->sendEvent(LB1, 1);
//
//}
