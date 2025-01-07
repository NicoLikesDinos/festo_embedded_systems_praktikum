#include "FestoCore.h"
#include "gtest/gtest.h"
#include "../tests/test_itemFsm.cpp"

#include "SortingTest.h"

#define USAGE "Usage %s -festo1 | -festo2\nEdit launch configuration -> Arguments: \"-festo1 | -festo2\"", argv[0]

void handleMainArguments(int argc, char** argv) {
	if (argc < 2) {
		printf(USAGE);
		 exit(EXIT_FAILURE);
	}
	else if (strcmp(argv[1], "-festo1") == 0) {
		g_isFesto1 = true;
		g_isFesto2 = false;
		g_festoNumber = 1;
		system("gns -s -Q");
	}
	else if (strcmp(argv[1], "-festo2") == 0) {
		g_isFesto1 = false;
		g_isFesto2 = true;
		g_festoNumber = 2;
		system("gns -Q");
	}
	else {
		printf(USAGE);
		exit(EXIT_FAILURE);
	}
}

int main(int argc, char** argv) {
	itemProfileTest();
//
//	printf("done\n");
//	return 0;

	//::testing::InitGoogleTest(&argc, argv);
	//int result = RUN_ALL_TESTS();


	handleMainArguments(argc, argv);
	{
		LOG("[Main] Hello World from FESTO_" << g_festoNumber << "!");

		FestoCore festoCore;
		festoCore.run();


	}
	LOG("[Main] end");
}
