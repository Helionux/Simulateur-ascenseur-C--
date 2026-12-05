#ifndef FLOOR_HPP
#define FLOOR_HPP

class Floor {
    private: 
        int levelNumber;

    public: 
        Floor(int number);

        int getLevelNumber() const;

        bool isGroundFloor() const;
        bool isBasement() const;
        bool isUpperFloor() const;
};

#endif