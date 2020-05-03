//
// Created by jaica on 15.04.2020.
//

#ifndef ADILETTE_STEP_H
#define ADILETTE_STEP_H

/**
 * Count the steps and calculate a rhythm
 */
class Step {

public:
    enum Rhythm {
        unknown, slow, middle, fast
    };

    long getStepCounter() const;

    Rhythm getRhythm() const;

    void addAStep();

private:
    long stepCounter = 0;
    long refTimestamp = 0;
    Rhythm rhythm = unknown;

    void updateRhythm();
};

#endif //ADILETTE_STEP_H
