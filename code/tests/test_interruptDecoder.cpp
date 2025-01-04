/*

#include <gtest/gtest.h>
#include <iostream>

#include "../src/InterruptDecoder.h"
#include "../src/Events.h"
#include "../src/Dispatcher.h"
#include "../src/DispatcherClient.h"
using namespace std;

class GTestClient : DispatcherClient {
public:
	~GTestClient() {
	    std::cout << "[GTestClient] Destructor" << std::endl;
	}

	GTestClient() {
		for (int i = 1; i < 11; i++) {
			subscribe(_PULSE_CODE_MINAVAIL + i);
		}
	}

	DispatcherClient::Event interruptTest() {
        return listen();
	}

	void handleEvents() {}
};

class test_interruptDecoder : public ::testing::Test{
protected:
    Dispatcher dispatcher;
    GTestClient client;
    InterruptDecoder decoder;
    

    void SetUp() override {
        decoder.initInerruptDecoder();
        decoder.runInterruptDecoder();
    }

    void TearDown() override {
        
    }
};

TEST_F(test_interruptDecoder, TestLS1) {
    std::cout << "LS1 1\n" << std::endl;
    DispatcherClient::Event event = client.interruptTest();

    EXPECT_EQ(event.type, LS1);
    EXPECT_EQ(event.value, 1);

    event = client.interruptTest();

    EXPECT_EQ(event.type, LS1);
    EXPECT_EQ(event.value, 0);
}

TEST_F(test_interruptDecoder, TestLS2) {
    std::cout << "LS2\n" << std::endl;
    DispatcherClient::Event event = client.interruptTest();


    EXPECT_EQ(event.type, LS2);
    EXPECT_EQ(event.value, 1);

    event = client.interruptTest();

    EXPECT_EQ(event.type, LS2);
    EXPECT_EQ(event.value, 0);
}

TEST_F(test_interruptDecoder, TestLS3) {
    std::cout << "LS3\n" << std::endl;
    DispatcherClient::Event event = client.interruptTest();

    EXPECT_EQ(event.type, LS3);
    EXPECT_EQ(event.value, 1);
    
    event = client.interruptTest();

    EXPECT_EQ(event.type, LS3);
    EXPECT_EQ(event.value, 0);
}

TEST_F(test_interruptDecoder, TestLS4) {
    std::cout << "LS4\n" << std::endl;
    DispatcherClient::Event event = client.interruptTest();

    EXPECT_EQ(event.type, LS4);
    EXPECT_EQ(event.value, 1);

    event = client.interruptTest();

    EXPECT_EQ(event.type, LS4);
    EXPECT_EQ(event.value, 0);
}

TEST_F(test_interruptDecoder, TestMetal) {
    std::cout << "Metal\n" << std::endl;
    DispatcherClient::Event event = client.interruptTest();

    EXPECT_EQ(event.type, METAL);
    EXPECT_EQ(event.value, 1);

    event = client.interruptTest();

    EXPECT_EQ(event.type, METAL);
    EXPECT_EQ(event.value, 0);
}

TEST_F(test_interruptDecoder, TestJunction) {
    std::cout << "Junction\n" << std::endl;
    DispatcherClient::Event event = client.interruptTest();

    EXPECT_EQ(event.type, JUNCTION_SENSOR);
    EXPECT_EQ(event.value, 1);

    event = client.interruptTest();

    EXPECT_EQ(event.type, JUNCTION_SENSOR);
    EXPECT_EQ(event.value, 0);
}

TEST_F(test_interruptDecoder, TestEStop) {
    std::cout << "EStop" << std::endl;
    DispatcherClient::Event event = client.interruptTest();

    EXPECT_EQ(event.type, E_STOP);
    EXPECT_EQ(event.value, 1);

    event = client.interruptTest();

    EXPECT_EQ(event.type, E_STOP);
    EXPECT_EQ(event.value, 0);
}

TEST_F(test_interruptDecoder, TestStartButton) {
    std::cout << "StartButton\n" << std::endl;
    DispatcherClient::Event event = client.interruptTest();

    EXPECT_EQ(event.type, START_BUTTON);
    EXPECT_EQ(event.value, 1);

    event = client.interruptTest();

    EXPECT_EQ(event.type, START_BUTTON);
    EXPECT_EQ(event.value, 0);
}

TEST_F(test_interruptDecoder, TestStopButton) {
    std::cout << "StopButton\n" << std::endl;
    DispatcherClient::Event event = client.interruptTest();

    EXPECT_EQ(event.type, STOP_BUTTON);
    EXPECT_EQ(event.value, 1);

    event = client.interruptTest();

    EXPECT_EQ(event.type, STOP_BUTTON);
    EXPECT_EQ(event.value, 0);
}

TEST_F(test_interruptDecoder, TestResetButton) {
    std::cout << "ResetButton\n" << std::endl;
    DispatcherClient::Event event = client.interruptTest();

    EXPECT_EQ(event.type, RESET_BUTTON);
    EXPECT_EQ(event.value, 1);

    event = client.interruptTest();

    EXPECT_EQ(event.type, RESET_BUTTON);
    EXPECT_EQ(event.value, 0);
}

*/
