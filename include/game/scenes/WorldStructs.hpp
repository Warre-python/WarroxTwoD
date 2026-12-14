#pragma once

struct Biomes {
    enum Type { Plains, Desert, Gold, Snow };
};

struct Blocks {
    struct Plains {
        static constexpr int Grass = 1;
        static constexpr int Stone1 = 2;
        static constexpr int Stone2 = 18;
        static constexpr int Dirt = 17;
        static constexpr int BridgeLeft = 10;
        static constexpr int BridgeMiddle = 11;
        static constexpr int BridgeRight = 12;
        static constexpr int Question = 33;
        static constexpr int Exclemation = 34;


    };
    struct Desert {
        static constexpr int Grass1 = 3;
        static constexpr int Grass2 = 35;
        static constexpr int Stone1 = 4;
        static constexpr int Stone2 = 20;
        static constexpr int Sand = 19;
        static constexpr int BridgeLeft = 26;
        static constexpr int BridgeMiddle = 27;
        static constexpr int BridgeRight = 28;
        static constexpr int Question = 36;
        static constexpr int Exclemation = 51;
    };

	struct Gold {
		static constexpr int Grass = 5;
        static constexpr int Stone1 = 6;
        static constexpr int Stone2 = 22;
        static constexpr int Dirt = 21;
        static constexpr int BridgeLeft = 42;
        static constexpr int BridgeMiddle = 43;
        static constexpr int BridgeRight = 44;
        static constexpr int Question = 38;
        static constexpr int Exclemation = 39;
	};

    struct Snow {
        static constexpr int Dirt = 8;
        static constexpr int SnowIce = 9;
        static constexpr int SnowStone = 24;
        static constexpr int Stone1 = 9;
        static constexpr int Stone2 = 25;
        static constexpr int Ice = 39;
        static constexpr int Question = 40;
        static constexpr int Exclemation = 41;
    };
};