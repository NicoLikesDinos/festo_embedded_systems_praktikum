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

#define H_MM (int)*(&g_calibrationValues.digitPerMillimeter)

#define H_UNKNOWN -1
#define H_BAND (int)*(&g_calibrationValues.beltHeight)
#define H_HIGH (H_MED - H_MM * 3)
#define H_MED (int)*(&g_calibrationValues.itemHeight)
#define H_LOW (H_BAND - H_MM * 9)
#define H_BIN1 (H_MED)
#define H_BIN0 (H_MED + H_MM * 3)

int idealizedHeights[] = {
	H_UNKNOWN, H_BAND, H_HIGH, H_MED, H_LOW, H_BIN1, H_BIN0
};

const char* idealizedHeightStrings[] = {
	"H_UNKNOWN", "H_BAND", "H_HIGH", "H_MED", "H_LOW", "H_BIN1", "H_BIN0"
};

struct Profile {
	int pattern[13];
	bool isValid = true;

    Profile(std::initializer_list<int> init) {
        std::copy(init.begin(), init.end(), pattern);
        isValid = true;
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


static std::map<ItemPayload::ItemType, Profile> heightProfiles = {
    {
        ItemPayload::ITEM_TYPE_BINARY_0,
        Profile{ { H_BAND, H_HIGH, H_BIN0, H_HIGH, H_BIN0, H_HIGH, H_BIN0, H_HIGH, H_BIN0, H_HIGH, H_BIN0, H_HIGH, H_BAND } }
    },
    {
        ItemPayload::ITEM_TYPE_BINARY_1,
        Profile{ { H_BAND, H_HIGH, H_BIN0, H_HIGH, H_BIN0, H_HIGH, H_BIN1, H_HIGH, H_BIN0, H_HIGH, H_BIN0, H_HIGH, H_BAND } }
    },
    {
        ItemPayload::ITEM_TYPE_BINARY_2,
        Profile{ { H_BAND, H_HIGH, H_BIN0, H_HIGH, H_BIN1, H_HIGH, H_BIN0, H_HIGH, H_BIN1, H_HIGH, H_BIN0, H_HIGH, H_BAND } }
    },
    {
        ItemPayload::ITEM_TYPE_BINARY_3,
        Profile{ { H_BAND, H_HIGH, H_BIN0, H_HIGH, H_BIN1, H_HIGH, H_BIN1, H_HIGH, H_BIN1, H_HIGH, H_BIN0, H_HIGH, H_BAND } }
    },
    {
        ItemPayload::ITEM_TYPE_BINARY_4,
        Profile{ { H_BAND, H_HIGH, H_BIN1, H_HIGH, H_BIN0, H_HIGH, H_BIN0, H_HIGH, H_BIN0, H_HIGH, H_BIN1, H_HIGH, H_BAND } }
    },
    {
        ItemPayload::ITEM_TYPE_BINARY_5,
        Profile{ { H_BAND, H_HIGH, H_BIN1, H_HIGH, H_BIN0, H_HIGH, H_BIN1, H_HIGH, H_BIN0, H_HIGH, H_BIN1, H_HIGH, H_BAND } }
    },
    {
        ItemPayload::ITEM_TYPE_BINARY_6,
        Profile{ { H_BAND, H_HIGH, H_BIN1, H_HIGH, H_BIN1, H_HIGH, H_BIN0, H_HIGH, H_BIN1, H_HIGH, H_BIN1, H_HIGH, H_BAND } }
    },
    {
        ItemPayload::ITEM_TYPE_BINARY_7,
        Profile{ { H_BAND, H_HIGH, H_BIN1, H_HIGH, H_BIN1, H_HIGH, H_BIN1, H_HIGH, H_BIN1, H_HIGH, H_BIN1, H_HIGH, H_BAND } }
    }
};

const char* printAllSection() {
	for(int i = 0; i < 7; i++) {
		LOG("[EvalItemType] Section " << idealizedHeightStrings[i] << ": " << idealizedHeights[i])
	}
}

const char* getSectionName(int height) {
	int closestDistance = INT_MAX;
	const char* closestName = "H_UNKNOWN";
	for (int i = 0; i < 7; i++) {
		int dist = abs(idealizedHeights[i] - height);
		if (dist <  closestDistance && dist < H_MM * 2) {
			closestName = idealizedHeightStrings[i];
			closestDistance = idealizedHeights[i];
		}
	}

	return closestName;
}

static int idealizeSection(int height) {
	int closestDistance = INT_MAX;
	int currentBest = H_UNKNOWN;
	for (int i = 0; i < 7; i++) {
		int dist = abs(idealizedHeights[i] - height);
		if (dist <  closestDistance && dist < H_MM * 2) {
			currentBest = idealizedHeights[i];
			closestDistance = idealizedHeights[i];
		}
	}

	return currentBest;
}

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

static void fill(std::vector<int>& data, int value, int start, int end) {
	if (start < 0 || end >= (int)data.size()) {
		LOG("error fill start or end out of range");
		exit(EXIT_FAILURE);
	}

	for (int i = start; i < end; ++i) {
		data[i] = value;
	}
}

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

static ItemPayload::ItemType getItemType(const std::vector<Section>& sections) {
	// loop sections and see if their height matches the the height of any profile
	// invalidate profiles that don't match
	int validSectionIt = 0;
	for (int i = 0; i < (int)sections.size(); i++) {
		auto& section = sections[i];
		//if (section.length < minSectionLength) {
		//	continue;
		//}

		if (i != 0 && i != (int)sections.size() - 1) {
			if ((sections[i - 1].height < section.height && section.height < sections[i + 1].height) ||
				(sections[i - 1].height > section.height && section.height > sections[i + 1].height)) {
				LOG("found settle\n");
				continue;
			}
		}

		int idealizedHeight = idealizeSection(section.height);

		LOG("section " << validSectionIt << " with height " << section.height << " idealized as " << idealizedHeight << "/" << getSectionName(section.height))

		int profileIt = 0;
		for(auto& profile : heightProfiles) {
			if (!profile.second.isValid) {
				profileIt++;
				continue;
			}

			profile.second.isValid = idealizedHeight == profile.second.pattern[validSectionIt];

			if (!profile.second.isValid) {
				LOG("number " << profileIt << " not valid anymore. it "<< validSectionIt << ", closestIdealizedHeight " << idealizedHeight << "/" << getSectionName(idealizedHeight) << ", expected " << profile.second.pattern[validSectionIt] << "/" << getSectionName(profile.second.pattern[validSectionIt]))
			}

			profileIt++;
		}

		LOG("section.height " << section.height << ", section.start " << section.startIndex << ", end " << section.startIndex + section.length)

		validSectionIt++;
	}

	// loop the profiles again and count the profiles that are still valid.
	// only one valid profile is expected
	// also reset the isValid variable for the next function call
	ItemPayload::ItemType validItemType = ItemPayload::ITEM_TYPE_UNKNOWN;
	int validProfiles = 0;
	int i = 0;
	for (auto& profile : heightProfiles) {
		if (profile.second.isValid) {
			validItemType = profile.first;
			validProfiles++;
			LOG("[GetItemType] number " << i << " is valid")
		}

		// reset for next use
		profile.second.isValid = true;
		i++;
	}

	// make sure only one profile is still valid. return ITEM_TYPE_UNKNOWN otherwise
	if (validProfiles != 1) {
		LOG("[SortingTest] valid profile count wasn't 1. it was " << validProfiles);
		return ItemPayload::ITEM_TYPE_UNKNOWN;
	}

	LOG("[SortingTest] valid profile found " << validItemType)

	return validItemType;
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

std::vector<int> removeSattles(std::vector<int> sections) {

	bool sattleFound;

	do {
		sattleFound = false;
		for (int i = 1; i < sections.size() - 1; i++) {
			auto& current = sections[i];
			auto& left = sections[i - 1];
			auto& right = sections[i + 1];

			int distToLeft = abs(left - current);
			int distToRight = abs(right - current);

			if (left <  current && current < right) {
				current= distToLeft < distToRight ? left : right;
				sattleFound = true;
			}
			else if (left > current && current > right) {
				current = distToRight < distToLeft ? right : left;
				sattleFound = true;
			}
		}
	} while (sattleFound);

	return sections;
}

std::vector<Section> removeSattles(std::vector<Section> sections) {

	bool sattleFound;

	do {
		sattleFound = false;
		for (int i = 1; i < sections.size() - 1; i++) {
			auto& current = sections[i];
			auto& left = sections[i - 1];
			auto& right = sections[i + 1];

			int distToLeft = abs(left.height - current.height);
			int distToRight = abs(right.height - current.height);

			if (left.height <  current.height && current.height < right.height) {
				current.height = distToLeft < distToRight ? left.height : right.height;
				sattleFound = true;
			}
			else if (left.height > current.height && current.height > right.height) {
				current.height = distToRight < distToLeft ? right.height : left.height;
				sattleFound = true;
			}
		}
	} while (sattleFound);

	return sections;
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

ItemPayload::ItemType evalItemType(std::vector<int> values, bool isMetal) {
	std::vector<Profile2> heightProfiles2 = {
	    Profile2(
	        ItemPayload::ITEM_TYPE_BINARY_0,
	        { H_BIN0, H_BIN0, H_BIN0, H_BIN0, H_BIN0 },
	        { H_HIGH, H_HIGH, H_HIGH, H_HIGH, H_HIGH, H_HIGH }
	    ),
	    Profile2(
	        ItemPayload::ITEM_TYPE_BINARY_1,
	        { H_BIN0, H_BIN0, H_BIN1, H_BIN0, H_BIN0 },
	        { H_HIGH, H_HIGH, H_HIGH, H_HIGH, H_HIGH, H_HIGH }
	    ),
	    Profile2(
	        ItemPayload::ITEM_TYPE_BINARY_2,
	        { H_BIN0, H_BIN1, H_BIN0, H_BIN1, H_BIN0 },
	        { H_HIGH, H_HIGH, H_HIGH, H_HIGH, H_HIGH, H_HIGH }
	    ),
	    Profile2(
	        ItemPayload::ITEM_TYPE_BINARY_3,
	        { H_BIN0, H_BIN1, H_BIN1, H_BIN1, H_BIN0 },
	        { H_HIGH, H_HIGH, H_HIGH, H_HIGH, H_HIGH, H_HIGH }
	    ),
	    Profile2(
	        ItemPayload::ITEM_TYPE_BINARY_4,
	        { H_BIN1, H_BIN0, H_BIN0, H_BIN0, H_BIN1 },
	        { H_HIGH, H_HIGH, H_HIGH, H_HIGH, H_HIGH, H_HIGH }
	    ),
	    Profile2(
	        ItemPayload::ITEM_TYPE_BINARY_5,
	        { H_BIN1, H_BIN0, H_BIN1, H_BIN0, H_BIN1 },
	        { H_HIGH, H_HIGH, H_HIGH, H_HIGH, H_HIGH, H_HIGH }
	    ),
	    Profile2(
	        ItemPayload::ITEM_TYPE_BINARY_6,
	        { H_BIN1, H_BIN1, H_BIN0, H_BIN1, H_BIN1 },
	        { H_HIGH, H_HIGH, H_HIGH, H_HIGH, H_HIGH, H_HIGH }
	    ),
	    Profile2(
	        ItemPayload::ITEM_TYPE_BINARY_7,
	        { H_BIN1, H_BIN1, H_BIN1, H_BIN1, H_BIN1 },
	        { H_HIGH, H_HIGH, H_HIGH, H_HIGH, H_HIGH, H_HIGH }
	    ),
		Profile2(
			ItemPayload::ITEM_TYPE_FLAT,
			{ },
			{ H_MED }
		),
		Profile2(
			ItemPayload::ITEM_TYPE_HIGH_W_HOLE_NO_METAL,
			{ H_LOW },
			{ H_HIGH, H_HIGH }
		),
		Profile2(
			ItemPayload::ITEM_TYPE_HIGH_NO_HOLE_NO_METAL,
			{ },
			{ H_HIGH }
		),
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

	values = removeSattles(values);

	valuesstring = "";
	for(int value : values) {
		valuesstring += std::to_string(value) + ";";
	}

	LOG("[EvalItemType] values after median and sattles " << valuesstring)

	std::vector<Section> sections = findSections(values, H_MM * 2, 1);

	// at least belt - some height - belt
	if (sections.size() < 3) {
		LOG("[EvalItemType] got less than 3 sections\n");
		return ItemPayload::ITEM_TYPE_UNKNOWN;
	}

	std::vector<Section> maxima = findMaxima(sections, H_MM * 2);
	std::vector<Section> minima = findMinima(sections, H_MM * 2);

	for (auto section : maxima) {
		LOG("maximum from " << section.startIndex << " to " << section.startIndex + section.length << " height " << section.height)
	}

	maxima = idealizeSections(maxima);
	minima = idealizeSections(minima);

	for (auto& profile : heightProfiles2) {
		if (profile.maxima.size() != maxima.size()) {
			LOG("[EvalItemType] Profile " << profile.type << " has " << profile.maxima.size() << " maxima while maxima.size() is " << maxima.size())
			profile.isValid = false;
			continue;
		}

		for(int i = 0; i < (int)profile.maxima.size(); i++) {
			if (profile.maxima[i] != maxima[i].height) {
				LOG("[EvalItemType] Profile " << profile.type <<
					" invalid at " << i <<
					" profile.maxima[i] " << profile.maxima[i] <<
					"/" << getSectionName(profile.maxima[i]) <<
					" != maxima[i].height " << maxima[i].height <<
					"/" << getSectionName(maxima[i].height)
				)
				profile.isValid = false;
				break;
			}
		}
	}

	for (auto& profile : heightProfiles2) {
		if (!profile.isValid) {
			continue;
		}

		if (profile.minima.size() != minima.size()) {
			LOG("[EvalItemType] Profile " << profile.type << " has " << profile.minima.size() << " minima while minima.size() is " << minima.size())
			profile.isValid = false;
			continue;
		}

		for(int i = 0; i < (int)profile.minima.size(); i++) {
			if (profile.minima[i] != minima[i].height) {
				LOG("[EvalItemType] Profile " << profile.type <<
					" invalid at " << i <<
					" profile.minima[i] " << profile.minima[i] <<
					"/" << getSectionName(profile.minima[i]) <<
					" != minima[i].height " << minima[i].height <<
					"/" << getSectionName(minima[i].height)
				)
				profile.isValid = false;
				break;
			}
		}
	}

	ItemPayload::ItemType validItemType = ItemPayload::ITEM_TYPE_UNKNOWN;
	int validProfileCount = 0;
	for (auto& profile : heightProfiles2) {
		if (profile.isValid) {
			LOG("[EvalItemType] Profile " << profile.type << " valid")
			validProfileCount++;
		}

		profile.isValid = true;
	}

	if (isMetal && validItemType == ItemPayload::ITEM_TYPE_HIGH_W_HOLE_NO_METAL) {
		validItemType = ItemPayload::ITEM_TYPE_HIGH_W_HOLE_W_METAL;
	}

	return validItemType;//getItemType(sections);
}
