/*
 * EvalType.cpp
 *
 *  Created on: 08.01.2025
 *      Author: Nico
 */

#include "EvalItemType.h"

#include <math.h>
#include <iostream>
#include <vector>
#include <map>
#include <array>
#include <string>

#include "Events.h"
#include "util.h"
#include "global.h"

#define min(a,b) ((a)<(b)?(a):(b))
#define max(a,b) ((a)>(b)?(a):(b))

#define H_MM *(int*)(&g_calibrationValues.digitPerMillimeter)
#define H_CALI *(int*)(&g_calibrationValues.itemHeight)

#define H_UNKNOWN -1
#define H_BAND (*(int*)(&g_calibrationValues.beltHeight) + 5000)
#define H_HIGH (H_CALI - H_MM * 4)
#define H_MED (H_CALI - H_MM)
#define H_LOW (H_CALI + H_MM * 12)
#define H_BIN1 (H_CALI - H_MM)
#define H_BIN0 (H_HIGH + H_MM * 6)

const char* idealizedHeightStrings[] = {
	"H_UNKNOWN", "H_BAND", "H_HIGH", "H_MED", "H_LOW", "H_BIN1", "H_BIN0"
};

struct Profile {
	ItemPayload::ItemType type;
	std::vector<int> pattern;
	int errorCount;

    Profile(ItemPayload::ItemType type, std::vector<int> init) {
    	this->type = type;
        pattern = init;
        errorCount = 0;
    }
};

struct Profile2 {
	std::vector<int> minima;
	std::vector<int> maxima;
	ItemPayload::ItemType type;

	bool isValid;

    Profile2(ItemPayload::ItemType itemType, std::vector<int> maxima, std::vector<int> minima) {
    	type = itemType;
    	this->maxima = maxima;
    	this->minima = minima;
    	isValid = true;
    }
};

struct Section {
    int startIndex;
    int length;
    int height;
};

void printAllSection() {
	int idealizedHeights[] = {
		H_UNKNOWN, H_BAND, H_HIGH, H_MED, H_LOW, H_BIN1, H_BIN0
	};

	for(int i = 0; i < 7; i++) {
		LOG("[EvalItemType] Section " << idealizedHeightStrings[i] << ": " << idealizedHeights[i])
	}
}

const char* getSectionName(int height) {
	int idealizedHeights[] = {
		H_UNKNOWN, H_BAND, H_HIGH, H_MED, H_LOW, H_BIN1, H_BIN0
	};

	int closestDistance = INT_MAX;
	const char* closestName = "H_UNKNOWN";
	for (int i = 0; i < 7; i++) {
		int dist = abs(idealizedHeights[i] - height);
		if (dist <  closestDistance && dist < H_MM * 10) {
			closestName = idealizedHeightStrings[i];
			closestDistance = dist;
		}
	}

	return closestName;
}

static int idealizeSection(int height) {
	int idealizedHeights[] = {
		H_UNKNOWN, H_BAND, H_HIGH, H_MED, H_LOW, H_BIN1, H_BIN0
	};

	int closestDistance = INT_MAX;
	int currentBest = H_UNKNOWN;
	for (int i = 0; i < 7; i++) {
		int dist = abs(idealizedHeights[i] - height);
		if (dist <  closestDistance && dist < H_MM * 10) {
			currentBest = idealizedHeights[i];
			closestDistance = dist;
		}
	}

	return currentBest;
}
/*
 * NOT USED
static void medianFilter(std::vector<int>& data, int kernelSize) {
    if (kernelSize % 2 == 0 || kernelSize <= 0) {
        printf("error kernel must be odd and positive\n");
        exit(EXIT_FAILURE);
    }

    int halfWindow = kernelSize / 2;
    std::vector<int> filteredData(data.size());

    for (size_t i = 0; i < data.size(); ++i) {
        std::vector<int> window;
        window.reserve(kernelSize);

        for (int j = -halfWindow; j <= halfWindow; ++j) {
            int idx = max(0, min(data.size() - 1, i + j));
            window.push_back(data[idx]);
        }

        std::sort(window.begin(), window.end());

        filteredData[i] = window[window.size() / 2];
    }

    data = filteredData;
}
*/

/*
 * NOT USED
static void smoothingFilter(std::vector<int>& data, int kernelSize) {
    if (kernelSize % 2 == 0 || kernelSize <= 0) {
        printf("error kernel must be odd and positive\n");
        exit(EXIT_FAILURE);
    }

    std::vector<int> filteredData(data.size());

    // cutting away some data but im filling it with band anyways
    for (size_t i = 0; i < data.size() - kernelSize; ++i) {
    	int sum = 0;
        for (int j = 0; j < kernelSize; j++) {
        	sum += data[j + i];
        }

        filteredData[i] = sum / kernelSize;
    }

    data = filteredData;
}
*/
/*
 * NOT USED
static int mean(const std::vector<int>& data, int start, int end) {
	if (start < 0 || end >= (int)data.size()) {
        printf("error mean start or end out of range\n");
        exit(EXIT_FAILURE);
	}

	int output = 0;
	int count = end - start;

	if (count < 1) {
        LOG("error mean range must be at least 1. start: " << start << ", end: " << end);
        exit(EXIT_FAILURE);
	}

    for (int i = start; i < end; ++i) {
        output += data[i];
    }

	return output / count;
}
*/

/*
 * NOT USED
static std::vector<Section> findSections(std::vector<int>& data, int sectionHeightThreashold, int minSectionLenght) {
	std::vector<Section> sections;

	int startIndex = 0;
	int i = 0;
	for (; i < (int)data.size(); i++) {
		// check if a new section is starting by checking if the threshold is reached
		if (fabs(data[i] - data[startIndex]) > sectionHeightThreashold) {
			int sectionLength = i - startIndex;
			if (sectionLength >= minSectionLenght) {
				sections.push_back({startIndex, sectionLength, mean(data, startIndex, i)});
			}
			startIndex = i;
		}
	}

	int sectionLength = i - startIndex;
	if (sectionLength >= minSectionLenght) {
		sections.push_back({startIndex, sectionLength, mean(data, startIndex, i - 1)});
	}

	return sections;
}
*/

int findClosestDifferentValue(const std::vector<int>& values, int start, int direction, int minDiff = 1) {
	int startValue = values[start];

	for (int i = start + direction; i < (int)values.size(); i += direction) {
		if (abs(startValue - values[i]) >= minDiff) {
			return i;
		}
	}

	return start;
}

void setValues(std::vector<int>& values, int value, int from, int to) {
	if (from == to) {
		values[from] = value;
		return;
	}

	for(int i = max(from, 0); i < min(to, (int)values.size()); i++) {
		values[i] = value;
	}
}

std::vector<int> removeSattles(std::vector<int> values) {
	bool sattleFound;

	int iterations = 0;
	do {
		iterations++;
		sattleFound = false;
		for (int i = 1; i < (int)values.size() - 1; i++) {
			int leftIndex = findClosestDifferentValue(values, i, -1);
			int rightIndex = findClosestDifferentValue(values, i, +1);

			if (leftIndex == i || rightIndex == i) {
				continue;
			}

			auto& current = values[i];
			auto& left = values[leftIndex];
			auto& right = values[rightIndex];

			int distToLeft = abs(left - current);
			int distToRight = abs(right - current);

			if (left <  current && current < right) {
				setValues(values, distToLeft < distToRight ? left : right, leftIndex + 1, rightIndex - 1);
				sattleFound = true;
			}
			else if (left > current && current > right) {
				setValues(values, distToRight < distToLeft ? right : left, leftIndex + 1, rightIndex - 1);
				sattleFound = true;
			}
		}
	} while (sattleFound);

	return values;
}

std::vector<int> findCentersOfConcurrentValues(const std::vector<int>& xValues, int minLenght) {
	std::vector<int> centers;

	//int size = (int)xValues.size();
	int startValue = xValues[0];
	int length = 1;

	for (int i = 1; i < (int)xValues.size(); i++) {
		if (xValues[i] != startValue + length) {
			if (length >= minLenght) centers.push_back(startValue + length / 2);
			startValue = xValues[i];
			length = 0;
		}
		length++;
	}

	if (length > 1) centers.push_back(startValue + length / 2);

	return centers;
}

std::vector<int> findMaxima(const std::vector<int>& values, int minLenght) {
	std::vector<int> maxima;

	for (int i = 1; i < (int)values.size() - 1; i++) {
		auto& current = values[i];
		auto& left = values[findClosestDifferentValue(values, i, -1)];
		auto& right = values[findClosestDifferentValue(values, i, +1)];

		if (left < current && current > right) {
			maxima.push_back(i);
		}
	}

	return findCentersOfConcurrentValues(maxima, minLenght);
}

std::vector<int> findMinima(const std::vector<int>& values, int minLenght) {
	std::vector<int> minima;

	for (int i = 1; i < (int)values.size() - 1; i++) {
		auto& current = values[i];
		auto& left = values[findClosestDifferentValue(values, i, -1)];
		auto& right = values[findClosestDifferentValue(values, i, +1)];

		if (left > current && current < right) {
			minima.push_back(i);
		}
	}

	return findCentersOfConcurrentValues(minima, minLenght);
}

std::vector<Section> findMaxima(const std::vector<Section>& sections, int minPresidence) {
	std::vector<Section> ret;

	for (int i = 1; i < (int)sections.size() - 1; i++) {
		auto& current = sections[i];
		auto& left = sections[i - 1];
		auto& right = sections[i + 1];

		if (left.height < current.height - minPresidence && current.height - minPresidence > right.height) {
			ret.push_back(current);
		}
	}

	return ret;
}

std::vector<Section> findMinima(const std::vector<Section>& sections, int minPresidence) {
	std::vector<Section> ret;

	for (int i = 1; i < (int)sections.size() - 1; i++) {
		auto& currentSection = sections[i];
		if (sections[i - 1].height > currentSection.height + minPresidence && currentSection.height + minPresidence < sections[i - 1].height) {
			ret.push_back(currentSection);
		}
	}

	return ret;
}

std::vector<Section> idealizeSections(const std::vector<Section>& sections) {
	std::vector<Section> ret = sections;

	for (auto& section : ret) {
		section.height = idealizeSection(section.height);
	}

	return ret;
}

std::vector<int> idealizeValues(std::vector<int> values) {
	for(uint32_t i = 0; i < values.size(); i++) {
		values[i] = idealizeSection(values[i]);
	}

	return values;
}

std::vector<int> heightFinder(const std::vector<int>& vals){
	std::vector<int> resu;

	int dmin = H_MM * 2;
	bool lastMax = true;
	int pmax = vals[1];
	int pmin = vals[1];

	for(const int& val : vals){
		if(lastMax){
			if(val > pmax){
				pmax = val;
			}else if(val + dmin < pmax){
				resu.push_back(pmax);
				pmin = val;
				lastMax = false;
			}
		}else{
			if(val < pmin){
				pmin = val;
			}else if(val - dmin > pmin){
				resu.push_back(pmin);
				pmax = val;
				lastMax = true;
			}
		}
	}

	return resu;
}

ItemPayload::ItemType evalItemType(std::vector<int> values, bool isMetal) {
	std::vector<Profile> heightProfiles = {
	    {
	        ItemPayload::ITEM_TYPE_BINARY_0,
	        { H_BAND, H_HIGH, H_UNKNOWN, H_HIGH, H_BIN0, H_HIGH, H_BIN0, H_HIGH, H_BIN0, H_HIGH, H_BIN0, H_HIGH }
	    },
			// alternative
			{
				ItemPayload::ITEM_TYPE_BINARY_0,
				{ H_BAND, H_HIGH, H_BIN0, H_HIGH, H_BIN0, H_HIGH, H_BIN0, H_HIGH, H_BIN0, H_HIGH }
			},
	    {
	        ItemPayload::ITEM_TYPE_BINARY_1,
	        { H_BAND, H_HIGH, H_UNKNOWN, H_HIGH, H_BIN0, H_HIGH, H_BIN1, H_HIGH, H_BIN0, H_HIGH, H_BIN0, H_HIGH }
	    },
			// alternative
			{
				ItemPayload::ITEM_TYPE_BINARY_1,
				{ H_BAND, H_HIGH, H_BIN0, H_HIGH, H_BIN1, H_HIGH, H_BIN0, H_HIGH, H_BIN0, H_HIGH }
			},
	    {
	        ItemPayload::ITEM_TYPE_BINARY_2,
	        { H_BAND, H_HIGH, H_UNKNOWN, H_HIGH, H_BIN1, H_HIGH, H_BIN0, H_HIGH, H_BIN1, H_HIGH, H_BIN0, H_HIGH }
	    },
			// alternative
			{
				ItemPayload::ITEM_TYPE_BINARY_2,
				{ H_BAND, H_HIGH, H_BIN1, H_HIGH, H_BIN0, H_HIGH, H_BIN1, H_HIGH, H_BIN0, H_HIGH }
			},
	    {
	        ItemPayload::ITEM_TYPE_BINARY_3,
	        { H_BAND, H_HIGH, H_UNKNOWN, H_HIGH, H_BIN1, H_HIGH, H_BIN1, H_HIGH, H_BIN1, H_HIGH, H_BIN0, H_HIGH }
	    },
			// alternative
			{
				ItemPayload::ITEM_TYPE_BINARY_3,
				{ H_BAND, H_HIGH, H_BIN1, H_HIGH, H_BIN1, H_HIGH, H_BIN1, H_HIGH, H_BIN0, H_HIGH }
			},
	    {
	        ItemPayload::ITEM_TYPE_BINARY_4,
	        { H_BAND, H_HIGH, H_UNKNOWN, H_HIGH, H_BIN0, H_HIGH, H_BIN0, H_HIGH, H_BIN0, H_HIGH, H_BIN1, H_HIGH }
	    },
			// alternative
			{
				ItemPayload::ITEM_TYPE_BINARY_4,
				{ H_BAND, H_HIGH, H_BIN0, H_HIGH, H_BIN0, H_HIGH, H_BIN0, H_HIGH, H_BIN1, H_HIGH }
			},
	    {
	        ItemPayload::ITEM_TYPE_BINARY_5,
	        { H_BAND, H_HIGH, H_UNKNOWN, H_HIGH, H_BIN0, H_HIGH, H_BIN1, H_HIGH, H_BIN0, H_HIGH, H_BIN1, H_HIGH }
	    },
			// alternative
			{
				ItemPayload::ITEM_TYPE_BINARY_5,
				{ H_BAND, H_HIGH, H_BIN0, H_HIGH, H_BIN1, H_HIGH, H_BIN0, H_HIGH, H_BIN1, H_HIGH }
			},
	    {
	        ItemPayload::ITEM_TYPE_BINARY_6,
	        { H_BAND, H_HIGH, H_UNKNOWN, H_HIGH, H_BIN1, H_HIGH, H_BIN0, H_HIGH, H_BIN1, H_HIGH, H_BIN1, H_HIGH }
	    },
			// alternative
			{
				ItemPayload::ITEM_TYPE_BINARY_6,
				{ H_BAND, H_HIGH, H_BIN1, H_HIGH, H_BIN0, H_HIGH, H_BIN1, H_HIGH, H_BIN1, H_HIGH }
			},
	    {
	        ItemPayload::ITEM_TYPE_BINARY_7,
	        { H_BAND, H_HIGH, H_UNKNOWN, H_HIGH, H_BIN1, H_HIGH, H_BIN1, H_HIGH, H_BIN1, H_HIGH, H_BIN1, H_HIGH }
	    },
			// alternative
			{
				ItemPayload::ITEM_TYPE_BINARY_7,
				{ H_BAND, H_HIGH, H_BIN1, H_HIGH, H_BIN1, H_HIGH, H_BIN1, H_HIGH, H_BIN1, H_HIGH }
			},
		{
			ItemPayload::ITEM_TYPE_FLAT,
			{ H_BAND, H_MED }
		},
		{
			ItemPayload::ITEM_TYPE_HIGH_W_HOLE_NO_METAL,
			{ H_BAND, H_HIGH, H_LOW, H_HIGH }
		},
			// alternativen
			{
				ItemPayload::ITEM_TYPE_HIGH_W_HOLE_NO_METAL,
				{ H_BAND, /*>*/H_HIGH, H_UNKNOWN,/*<*/ H_HIGH, H_LOW, H_HIGH }
			},
			{
				ItemPayload::ITEM_TYPE_HIGH_W_HOLE_NO_METAL,
				{ H_BAND, H_HIGH, H_LOW, H_HIGH, /*>*/H_UNKNOWN, H_HIGH/*<*/ }
			},
			{
				ItemPayload::ITEM_TYPE_HIGH_W_HOLE_NO_METAL,
				{ H_BAND, /*>*/H_HIGH, H_UNKNOWN,/*<*/ H_HIGH, H_LOW, H_HIGH, /*>*/H_UNKNOWN, H_HIGH/*<*/ }
			},
		{
			ItemPayload::ITEM_TYPE_HIGH_NO_HOLE_NO_METAL,
			{ H_BAND, H_HIGH }
		},
	};

	if (values.size() < 50) {
		LOG("[EvalItemType] there were less than 50 values. this can't be enough for a valid profile\n");
		return ItemPayload::ITEM_TYPE_UNKNOWN;
	}

	// wow thats a shitty fix for the last section having only one belt value
	for (int i = 0; i < 50; i++) {
		values.insert(values.begin(), H_BAND);
		values.push_back(H_BAND);
	}

	std::string valuesstring = "";
	for(int value : values) {
		valuesstring += std::to_string(value) + ";";
	}

	LOG("[EvalItemType] values " << valuesstring)

	printAllSection();

	//medianFilter(values, 3);

	valuesstring = "";
	for(int value : values) {
		valuesstring += std::to_string(value) + ";";
	}

	LOG("[EvalItemType] values after med " << valuesstring)

	values = removeSattles(values);

	valuesstring = "";
	for(int value : values) {
		valuesstring += std::to_string(value) + ";";
	}

	LOG("[EvalItemType] values after sattle " << valuesstring)

	std::vector<int> heightFinderResult;
	heightFinderResult = heightFinder(values);

	for(auto value : heightFinderResult) {
		LOG("[EvalItemType] heightfinder result " << value << "/" << getSectionName(value))
	}

	heightFinderResult = idealizeValues(heightFinderResult);

	for(auto value : heightFinderResult) {
		LOG("[EvalItemType] heightfinder result " << value << "/" << getSectionName(value))
	}

	// loop all profiles and invalidate them if the heights dont match
	for (auto& profile : heightProfiles) {
		if (profile.pattern.size() != heightFinderResult.size()) {
			LOG("[EvalItemType] Profile " << profile.type << " has " << profile.pattern.size() << " heights while heightFinderResult.size() is " << heightFinderResult.size())
			profile.errorCount = abs(profile.pattern.size() - heightFinderResult.size());
			//continue;
		}

		for(int i = 0; i < (int)profile.pattern.size(); i++) {
			if (profile.pattern[i] != H_UNKNOWN && profile.pattern[i] != heightFinderResult[i]) {
				LOG("[EvalItemType] Profile " << profile.type <<
					" invalid at " << i <<
					" profile.pattern.[i] " << profile.pattern[i] <<
					"/" << getSectionName(profile.pattern[i]) <<
					" != values[maxima[i]] " << heightFinderResult[i] <<
					"/" << getSectionName(heightFinderResult[i])
				)

				profile.errorCount++;
				if (profile.errorCount > 4) {
					break;
				}
			}
		}
	}

	// count how many profiles are valid
	ItemPayload::ItemType validItemType = ItemPayload::ITEM_TYPE_UNKNOWN;
	int validProfileCount = 0;
	int lowestErrorCount = 1; //INT_MAX;
	for (auto& profile : heightProfiles) {
		if (profile.errorCount < lowestErrorCount) {
			lowestErrorCount = profile.errorCount;
			validItemType = profile.type;
			validProfileCount = 1;
		}
		else if (profile.errorCount == lowestErrorCount) {
			validItemType = ItemPayload::ITEM_TYPE_UNKNOWN;
			validProfileCount++;
		}
	}

	LOG("[EvalItemType] validProfileCount " << validProfileCount)
	LOG("[EvalItemType] lowestErrorCount " << lowestErrorCount)

	// make sure only one profile is valid
	if (validProfileCount != 1) {
		LOG("[EvalItemType] validProfileCount is not 1")
		return ItemPayload::ITEM_TYPE_UNKNOWN;
	}

	LOG("[EvalItemType] Profile " << validItemType << " valid")

	// change the item type if the item has metal
	if (isMetal) {
		if (validItemType == ItemPayload::ITEM_TYPE_HIGH_W_HOLE_NO_METAL) {
			LOG("[EvalItemType] Item has metal and now is ITEM_TYPE_HIGH_W_HOLE_W_METAL")
			validItemType = ItemPayload::ITEM_TYPE_HIGH_W_HOLE_W_METAL;
		}
		else {
			LOG("[EvalItemType] Item has metal but the profile shouldn't have metal")
			validItemType = ItemPayload::ITEM_TYPE_UNKNOWN;
		}
	}

	return validItemType;
}
