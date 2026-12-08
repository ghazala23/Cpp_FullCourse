
#include <iostream>
#include <string>
#include <limits>
#include <iomanip>
using namespace std;

// Project: Urban Traffic Flow and Adaptive Signal Timing Simulator

const int DIRECTIONS = 4;
const int LANES = 2;

const int TOTAL_GREEN_TIME = 60;
const int MIN_GREEN_TIME = 10;
const int MAX_GREEN_TIME = 50;

const int SECONDS_PER_VEHICLE = 3;

// Congestion thresholds
const int LOW_TRAFFIC_LIMIT = 10;
const int MODERATE_TRAFFIC_LIMIT = 25;

// Structure to store information about each road
struct Road
{
    string direction;
    int vehicles[LANES];
};

// Function to get a valid non-negative number
int getValidNumber(string message)
{
    int number;

    while (true)
    {
        cout << message;
        cin >> number;

        if (cin.fail() || number < 0 || number > 100000)
        {
            cout << "Invalid input. Enter a number from 0 to 100000.\n";

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        else
        {
            return number;
        }
    }
}

// Function to calculate total vehicles in a direction
int calculateDirectionTraffic(Road* roads, int direction)
{
    int total = 0;

    for (int i = 0; i < LANES; i++)
    {
        total += roads[direction].vehicles[i];
    }

    return total;
}

// Function to calculate total remaining vehicles
int calculateRemainingTraffic(Road roads[])
{
    int total = 0;

    for (int i = 0; i < DIRECTIONS; i++)
    {
        for (int j = 0; j < LANES; j++)
        {
            total += roads[i].vehicles[j];
        }
    }

    return total;
}

// Function to enter new vehicle arrivals
// Also records new arrivals separately for the report
void enterTraffic(Road roads[], int arrivals[][LANES])
{
    cout << "\n========== ENTER NEW TRAFFIC ==========\n";

    Road* roadPointer = roads;

    for (int i = 0; i < DIRECTIONS; i++)
    {
        cout << "\nDirection: " << roadPointer[i].direction << endl;

        for (int j = 0; j < LANES; j++)
        {
            string message = "Enter new vehicles in Lane ";
            message += to_string(j + 1);
            message += ": ";

            int newVehicles = getValidNumber(message);

            arrivals[i][j] = newVehicles;

            // Add new arrivals to existing queue
            roadPointer[i].vehicles[j] += newVehicles;
        }
    }
}

// Function to calculate total vehicles cleared
int calculateTotalCleared(int cleared[][LANES])
{
    int total = 0;

    for (int i = 0; i < DIRECTIONS; i++)
    {
        for (int j = 0; j < LANES; j++)
        {
            total += cleared[i][j];
        }
    }

    return total;
}

// Function to calculate total new arrivals
int calculateTotalArrivals(int arrivals[][LANES])
{
    int total = 0;

    for (int i = 0; i < DIRECTIONS; i++)
    {
        for (int j = 0; j < LANES; j++)
        {
            total += arrivals[i][j];
        }
    }

    return total;
}

// Function to calculate adaptive green-light timing
void calculateSignalTiming(
    Road roads[],
    int& northSouthTime,
    int& eastWestTime)
{
    int northSouthTraffic =
        calculateDirectionTraffic(roads, 0) +
        calculateDirectionTraffic(roads, 1);

    int eastWestTraffic =
        calculateDirectionTraffic(roads, 2) +
        calculateDirectionTraffic(roads, 3);

    int totalTraffic = northSouthTraffic + eastWestTraffic;

    // If there are no vehicles, divide time equally
    if (totalTraffic == 0)
    {
        northSouthTime = 30;
        eastWestTime = 30;
    }
    else
    {
        // Allocate green time proportionally
        northSouthTime =
            (TOTAL_GREEN_TIME * northSouthTraffic) / totalTraffic;

        // Apply minimum and maximum limits
        if (northSouthTime < MIN_GREEN_TIME)
        {
            northSouthTime = MIN_GREEN_TIME;
        }

        if (northSouthTime > MAX_GREEN_TIME)
        {
            northSouthTime = MAX_GREEN_TIME;
        }

        // Remaining time goes to East-West
        eastWestTime = TOTAL_GREEN_TIME - northSouthTime;
    }
}

// Function to simulate vehicles passing through a signal phase
void simulatePhase(
    Road roads[],
    int firstDirection,
    int secondDirection,
    int greenTime,
    int cleared[][LANES])
{
    // Each lane can pass one vehicle every 3 seconds
    int capacity = greenTime / SECONDS_PER_VEHICLE;

    int directions[2] = {firstDirection, secondDirection};

    for (int i = 0; i < 2; i++)
    {
        int direction = directions[i];

        for (int j = 0; j < LANES; j++)
        {
            if (roads[direction].vehicles[j] >= capacity)
            {
                cleared[direction][j] = capacity;
            }
            else
            {
                cleared[direction][j] =
                    roads[direction].vehicles[j];
            }

            // Remove cleared vehicles from the queue
            roads[direction].vehicles[j] -=
                cleared[direction][j];
        }
    }
}

// Function to determine congestion status
string getCongestionStatus(int vehicles)
{
    if (vehicles == 0)
    {
        return "CLEAR";
    }
    else if (vehicles <= LOW_TRAFFIC_LIMIT)
    {
        return "LOW";
    }
    else if (vehicles <= MODERATE_TRAFFIC_LIMIT)
    {
        return "MODERATE";
    }
    else
    {
        return "HEAVY";
    }
}

// Function to display the complete traffic report
void displayReport(
    Road roads[],
    int cleared[][LANES],
    int arrivals[][LANES],
    int previousQueue[],
    int northSouthTime,
    int eastWestTime,
    int roundNumber)
{
    int totalPrevious = 0;
    int totalArrivals = calculateTotalArrivals(arrivals);
    int totalCleared = calculateTotalCleared(cleared);
    int totalRemaining = calculateRemainingTraffic(roads);

    for (int i = 0; i < DIRECTIONS; i++)
    {
        totalPrevious += previousQueue[i];
    }

    int totalAvailable = totalPrevious + totalArrivals;

    double overallThroughput = 0.0;

    if (totalAvailable > 0)
    {
        overallThroughput =
            (static_cast<double>(totalCleared) / totalAvailable) * 100;
    }

    cout << fixed << setprecision(2);

    cout << "\n\n";
    cout << "==========================================================================\n";
    cout << "                  URBAN TRAFFIC SIMULATION REPORT\n";
    cout << "==========================================================================\n";

    cout << "Round Number: " << roundNumber << endl;

    // ------------------------------------------------
    // 1. SIGNAL TIMING REPORT
    // ------------------------------------------------

    cout << "\n";
    cout << "------------------------- SIGNAL TIMING REPORT --------------------------\n";

    cout << left
         << setw(18) << "Direction"
         << setw(20) << "Signal Phase"
         << setw(18) << "Green Time"
         << "Status\n";

    cout << "--------------------------------------------------------------------------\n";

    cout << left
         << setw(18) << "North"
         << setw(20) << "North-South"
         << setw(18) << northSouthTime
         << "GREEN\n";

    cout << left
         << setw(18) << "South"
         << setw(20) << "North-South"
         << setw(18) << northSouthTime
         << "GREEN\n";

    cout << left
         << setw(18) << "East"
         << setw(20) << "East-West"
         << setw(18) << eastWestTime
         << "GREEN\n";

    cout << left
         << setw(18) << "West"
         << setw(20) << "East-West"
         << setw(18) << eastWestTime
         << "GREEN\n";

    cout << "--------------------------------------------------------------------------\n";

    cout << "North-South Phase Total : "
         << northSouthTime << " seconds\n";

    cout << "East-West Phase Total   : "
         << eastWestTime << " seconds\n";

    cout << "Total Green Time        : "
         << northSouthTime + eastWestTime << " seconds\n";

    // ------------------------------------------------
    // 2. DIRECTION-WISE TRAFFIC SUMMARY
    // ------------------------------------------------

    cout << "\n";
    cout << "---------------------- DIRECTION-WISE TRAFFIC SUMMARY -------------------\n";

    cout << left
         << setw(12) << "Direction"
         << right
         << setw(10) << "Previous"
         << setw(10) << "Arrivals"
         << setw(10) << "Available"
         << setw(10) << "Cleared"
         << setw(11) << "Remaining"
         << setw(11) << "Throughput"
         << "   Status\n";

    cout << "--------------------------------------------------------------------------\n";

    int highestTraffic = -1;
    int lowestTraffic = 1000000000;

    string busiestDirection;
    string leastBusyDirection;

    int maximumLaneQueue = -1;
    string maximumQueueDirection;
    int maximumQueueLane = 0;

    int directionCleared[DIRECTIONS] = {0};

    for (int i = 0; i < DIRECTIONS; i++)
    {
        int directionArrivals = 0;
        int directionAvailable = 0;

        for (int j = 0; j < LANES; j++)
        {
            directionArrivals += arrivals[i][j];
            directionCleared[i] += cleared[i][j];
        }

        directionAvailable = previousQueue[i] + directionArrivals;

        int remaining = calculateDirectionTraffic(roads, i);

        double directionThroughput = 0.0;

        if (directionAvailable > 0)
        {
            directionThroughput =
                (static_cast<double>(directionCleared[i])
                 / directionAvailable) * 100;
        }

        cout << left << setw(12) << roads[i].direction
             << right
             << setw(10) << previousQueue[i]
             << setw(10) << directionArrivals
             << setw(10) << directionAvailable
             << setw(10) << directionCleared[i]
             << setw(11) << remaining
             << setw(10) << directionThroughput << "%"
             << "   " << getCongestionStatus(remaining)
             << endl;

        if (remaining > highestTraffic)
        {
            highestTraffic = remaining;
            busiestDirection = roads[i].direction;
        }

        if (remaining < lowestTraffic)
        {
            lowestTraffic = remaining;
            leastBusyDirection = roads[i].direction;
        }
    }

    cout << "--------------------------------------------------------------------------\n";

    cout << left << setw(12) << "TOTAL"
         << right
         << setw(10) << totalPrevious
         << setw(10) << totalArrivals
         << setw(10) << totalAvailable
         << setw(10) << totalCleared
         << setw(11) << totalRemaining
         << setw(10) << overallThroughput << "%"
         << endl;

    // ------------------------------------------------
    // 3. LANE-WISE TRAFFIC REPORT
    // ------------------------------------------------

    cout << "\n";
    cout << "-------------------------- LANE-WISE TRAFFIC REPORT ----------------------\n";

    cout << left
         << setw(14) << "Direction"
         << setw(10) << "Lane"
         << setw(12) << "Arrivals"
         << setw(12) << "Cleared"
         << setw(12) << "Remaining"
         << "Status\n";

    cout << "--------------------------------------------------------------------------\n";

    for (int i = 0; i < DIRECTIONS; i++)
    {
        for (int j = 0; j < LANES; j++)
        {
            cout << left
                 << setw(14) << roads[i].direction
                 << setw(10) << j + 1
                 << setw(12) << arrivals[i][j]
                 << setw(12) << cleared[i][j]
                 << setw(12) << roads[i].vehicles[j]
                 << getCongestionStatus(roads[i].vehicles[j])
                 << endl;

            if (roads[i].vehicles[j] > maximumLaneQueue)
            {
                maximumLaneQueue = roads[i].vehicles[j];
                maximumQueueDirection = roads[i].direction;
                maximumQueueLane = j + 1;
            }
        }
    }

    // ------------------------------------------------
    // 4. CONGESTION ANALYSIS
    // ------------------------------------------------

    cout << "\n";
    cout << "---------------------------- CONGESTION ANALYSIS -------------------------\n";

    cout << "Busiest Direction       : "
         << busiestDirection << " (" << highestTraffic
         << " vehicles)\n";

    cout << "Least Busy Direction    : "
         << leastBusyDirection << " (" << lowestTraffic
         << " vehicles)\n";

    if (maximumLaneQueue > 0)
    {
        cout << "Largest Lane Queue      : "
             << maximumQueueDirection
             << ", Lane " << maximumQueueLane
             << " (" << maximumLaneQueue << " vehicles)\n";
    }
    else
    {
        cout << "Largest Lane Queue      : No waiting vehicles\n";
    }

    cout << "Total Remaining Traffic : "
         << totalRemaining << " vehicles\n";

    // ------------------------------------------------
    // 5. OVERALL INTERSECTION STATUS
    // ------------------------------------------------

    cout << "\n";
    cout << "------------------------ OVERALL INTERSECTION STATUS --------------------\n";

    if (totalRemaining == 0)
    {
        cout << "Traffic Status       : ALL QUEUES CLEAR\n";
        cout << "Congestion Level     : CLEAR\n";
    }
    else
    {
        cout << "Traffic Status       : VEHICLES ARE STILL WAITING\n";

        if (highestTraffic > MODERATE_TRAFFIC_LIMIT)
        {
            cout << "Congestion Level     : HEAVY\n";
        }
        else if (highestTraffic > LOW_TRAFFIC_LIMIT)
        {
            cout << "Congestion Level     : MODERATE\n";
        }
        else
        {
            cout << "Congestion Level     : LOW\n";
        }
    }

    cout << "Vehicles Available  : " << totalAvailable << endl;
    cout << "Vehicles Cleared    : " << totalCleared << endl;
    cout << "Vehicles Remaining  : " << totalRemaining << endl;

    cout << "Overall Throughput  : " << overallThroughput << "%\n";

    cout << "==========================================================================\n";
    cout << "                       END OF TRAFFIC REPORT\n";
    cout << "==========================================================================\n";
}

// Main function
int main()
{
    Road roads[DIRECTIONS] =
    {
        {"North", {0, 0}},
        {"South", {0, 0}},
        {"East",  {0, 0}},
        {"West",  {0, 0}}
    };

    int roundNumber = 1;
    int choice;

    cout << "==========================================================================\n";
    cout << "             URBAN TRAFFIC FLOW AND ADAPTIVE SIGNAL\n";
    cout << "                         TIMING SIMULATOR\n";
    cout << "==========================================================================\n";

    do
    {
        cout << "\n\n=========================== ROUND "
             << roundNumber << " ===========================\n";

        // Store previous queue for each direction
        int previousQueue[DIRECTIONS] = {0};

        for (int i = 0; i < DIRECTIONS; i++)
        {
            previousQueue[i] =
                calculateDirectionTraffic(roads, i);
        }

        // Store new arrivals separately
        int arrivals[DIRECTIONS][LANES] = {0};

        // Enter new traffic
        enterTraffic(roads, arrivals);

        int northSouthTime;
        int eastWestTime;

        // Calculate adaptive signal timing
        calculateSignalTiming(
            roads,
            northSouthTime,
            eastWestTime
        );

        // Store cleared vehicles
        int cleared[DIRECTIONS][LANES] = {0};

        // North and South signal phase
        simulatePhase(
            roads,
            0,
            1,
            northSouthTime,
            cleared
        );

        // East and West signal phase
        simulatePhase(
            roads,
            2,
            3,
            eastWestTime,
            cleared
        );

        // Display complete traffic report
        displayReport(
            roads,
            cleared,
            arrivals,
            previousQueue,
            northSouthTime,
            eastWestTime,
            roundNumber
        );

        // Ask whether to continue
        cout << "\nWould you like to run another simulation round?\n";
        cout << "Enter 1 for YES or 0 for NO: ";

        cin >> choice;

        while (cin.fail() || (choice != 0 && choice != 1))
        {
            cout << "Invalid choice. Please enter 1 or 0: ";

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cin >> choice;
        }

        if (choice == 1)
        {
            roundNumber++;
        }

    } while (choice == 1);

    cout << "\nThank you for using the Traffic Simulator!\n";
    cout << "Simulation completed successfully.\n";

    return 0;
}
