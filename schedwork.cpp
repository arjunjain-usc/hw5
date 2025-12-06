#ifndef RECCHECK
#include <set>
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
// add or remove necessary headers as you please

#endif

#include "schedwork.h"

using namespace std;

// a constant that can be used to indicate an INVALID 
// worker ID if that is useful to your implementation.
// Feel free to not use or delete.
static const Worker_T INVALID_ID = (unsigned int)-1;


// Add prototypes for any helper functions here
bool backtrack(
    const AvailabilityMatrix& avail,
    const size_t dailyNeed,
    const size_t maxShifts,
    DailySchedule& sched,
    std::vector<size_t>& shiftCount,
    size_t day,
    size_t slot
);


// Add your implementation of schedule() and other helper functions here

bool schedule(
    const AvailabilityMatrix& avail,
    const size_t dailyNeed,
    const size_t maxShifts,
    DailySchedule& sched
)
{
    if(avail.size() == 0U){
        return false;
    }
    sched.clear();
    // Add your code below
    sched = DailySchedule(avail.size(), std::vector<Worker_T>(dailyNeed, INVALID_ID));
    std::vector<size_t> shiftCount(avail[0].size(), 0);
    return backtrack(avail, dailyNeed, maxShifts, sched, shiftCount, 0, 0);





}

bool backtrack(
    const AvailabilityMatrix& avail,
    const size_t dailyNeed,
    const size_t maxShifts,
    DailySchedule& sched,
    std::vector<size_t>& shiftCount,
    size_t day,
    size_t slot
)
{
    if(day == avail.size()) {
        return true;
    }

    if(slot == dailyNeed) {
        return backtrack(avail, dailyNeed, maxShifts, sched, shiftCount, day+1, 0);
    }

    for(size_t worker = 0; worker < avail[0].size(); worker++) {
        if(avail[day][worker] && shiftCount[worker] < maxShifts) {

            bool alreadyAssigned = false;
            for(size_t i = 0; i < slot; i++) {
                if(sched[day][i] == worker) {
                    alreadyAssigned = true;
                    break;
                }
            }
            if(alreadyAssigned) {
                continue;
            }

            sched[day][slot] = worker;
            shiftCount[worker]++;

            if(backtrack(avail, dailyNeed, maxShifts, sched, shiftCount, day, slot+1)) {
                return true;
            }

            sched[day][slot] = INVALID_ID;
            shiftCount[worker]--;
        }
    }

    return false;
}
