// requires a custom version of the HCSR04 library that allows switching the trigger pin
#include "HCSR04.h"
#include "Filters.h"

//Idea: Alternatively, there could be a function addGroup( triggerPin, echoPins )
//Idea: copy the trigger pins array rather than referencing it???

/*******************************************************************************
 * @brief Manages the HCSR04 class to enable multiple trigger pins and echo groups
 * 
 * @details
 * Usage: Create an instance of the class using the default constructor and then 
 *        call the begin function with the specified parameters. 
 *        (IF USING AJ-SRO4M, the following applies) If there is only
 *        1 group of echos, the program pings too fast and causes the detectors to
 *        fail reading (returning -1) every other ping, but two groups is enough
 *        so that this doesn't happen.
 * 
 * @tparam: triggerPinCount The number of trigger pins
 * @tparam: echoCount the number of echos (not the number of echo pins)
*******************************************************************************/
template<uint8_t triggerPinCount, uint8_t echoCount>
class HCSR04Manager {
public:
    /** @brief Holds the distances after calling getDistances */
    float lastResults[echoCount];

    /** @brief Default constructor, remember to use begin function */
    HCSR04Manager()
    : echoGroupSize( echoCount / triggerPinCount )
    {}

    float* getDistances();

    /** @brief Returns the number of echos (not the number of echo pins) */
    uint8_t getEchoCount() {
        return echoCount;
    }
    /** @brief Returns the group size of an echo group */
    uint8_t getEchoGroupSize() {
        return this->echoGroupSize;
    }
    /** @brief Returns the number of trigger pins */
    uint8_t getTriggerPinCount() {
        return this->triggerPinCount;
    }
    /** @brief Returns the number of trigger pins */
    uint8_t getNumberOfEchoGroups() {
        return echoCount / this->echoGroupSize;
    }


    void begin( uint8_t* triggerPins, uint8_t* echoPins );

private:
    /** @brief References the trigger pins array passed in */
    uint8_t* triggerPins;
    /** @brief The size of the echo groups */
    const uint8_t echoGroupSize;
    /** @brief References the echo pins array passed in */
    uint8_t* echoPins;
};


/*******************************************************************************
 * @brief Initializes the HCSR04Manager class
 * 
 * @details
 * Sets internal variables in the manager and sets up the HCSR04 class to 
 * use multiple trigger pins. The passed in argument arrays must exist for the
 * life HCSR04Manager class as the reference is store rather than copying the
 * array
 * 
 * @param triggerPins A reference to the trigger pins
 * @param echoPins A reference to the echoPins
*******************************************************************************/
template<uint8_t triggerPinCount, uint8_t echoCount>
void HCSR04Manager<triggerPinCount, echoCount>::begin( uint8_t* triggerPins, uint8_t* echoPins ) {
    //Set internal variables from given arguments
    this->triggerPins = triggerPins;
    this->echoPins = echoPins;
    
    //setup the HCSR04 Class
    for ( int i = 0; i < triggerPinCount; i++ )
        HCSR04.begin( triggerPins[i], echoPins, echoGroupSize );
}


/*******************************************************************************
 * @brief Updates the distances from the echo's and returns them
 * 
 * @details
 * Updates the distances from the echo's in the classes internal variable
 * lastResults. A pointer to the lastDistances variable is then returned
 * 
 * @param triggerPins A reference to the trigger pins
 * @param echoPins A reference to the echoPins
 * 
 * @returns A pointer to the updated distances returned from the echos
*******************************************************************************/
template<uint8_t triggerPinCount, uint8_t echoCount>
float* HCSR04Manager<triggerPinCount, echoCount>::getDistances()
{
    // trigger each group (currently just one sensor per group) to measure distance
    for (int triggerGroup = 0; triggerGroup < triggerPinCount; triggerGroup++)
    {
        // swap out the trigger pin that the library is using
        HCSR04.triggerPin = triggerPins[triggerGroup];
        double *distance = HCSR04.measureDistanceCm();
        //put the distances in the lastResults variable (offset by the current triggerGroup)
        for ( int i = 0; i < echoGroupSize; i++ )
            lastResults[(echoGroupSize * triggerGroup) + i] = distance[i];
    }

    return lastResults;
}