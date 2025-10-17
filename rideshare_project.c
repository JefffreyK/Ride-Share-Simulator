/*
* Name: Jeffrey Kotz
* Windows OS
* Description: This program will represent a rideshare program which can be setup by an admin user, letting the user
* add multiple rideshares before entering rider mode where riders can choose from a list of rideshare organizations
* which will be displayed to the rider alongside their current ratings. After the program is exited by a admin user
* a report for each rideshare will be displayed to the console, and will be written as a report to a  file for each
* rideshare
*/

// Includes files for input/output, boolean values, string functions, limits, and etcetera
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
#include <string.h>
#include <ctype.h>

// used to generate random number of minutes based on number of miles
#define MIN_RAND_MINUTES_FACTOR 1.2
#define MAX_RAND_MINUTES_FACTOR 1.5
// Maximum length of a string
#define STRING_LENGTH 80
// Two dimensional array storage amounts for rows and columns of survey data
#define SURVEY_RIDER_ROWS 5
#define SURVEY_CATEGORIES 3
// login and sentinel values
#define CORRECT_ID "id1"
#define CORRECT_PASSCODE "abcd"
#define LOGIN_MAX_ATTEMPTS 3
#define SENTINAL_NEG1 -1
// Folder Path
#define RIDESHARE_FOLDER "C:\\rideshare\\"

// Mins and maxes
#define MIN_MILES 1
#define MAX_MILES 100
#define MIN_SETUP 0.1
#define MAX_SETUP 60
#define MIN_RATING 1
#define MAX_RATING 5
// Constants for characters which represent yes and no
#define YES "Yy"
#define NO "Nn"

// Survey Categories
const char* surveyCategories[SURVEY_CATEGORIES] = { "Safety", "Cleanliness", "Comfort"};

// Structure containing information for rideshare
// typedef is used so each rideShare structure can be referenced as RideShare
typedef struct rideShare {
    // ride calculation values
    double baseFare;
    double costPerMinute;
    double costPerMile;
    double minFlatRate;
    char organizationName[STRING_LENGTH];
    // current rider amounts
    double fare;
    double miles;
    unsigned int minutes;
    // Totals of all drivers
    double totalFare;
    double totalMiles;
    unsigned int totalMinutes;
    unsigned int riderCount;
    unsigned int surveyCount;
    // Survey data
    unsigned int riderSurveys[SURVEY_RIDER_ROWS][SURVEY_CATEGORIES];
    double surveyAverages[SURVEY_CATEGORIES];
    // random min and max values
    unsigned int randMin;
    unsigned int randMax;
    // Member ptr reference to another structure of the same type to act as link in the linked list
    struct rideShare* nextRideShare;
} RideShare;


// ITER01 Prototypes
double getValidDoubleSentinel(double min, double max, int sentinel);
double getValidDouble(double min, double max);
int calculateRandomNumber(int min, int max);
double calculateFare(double baseCost, double minuteCost, double mileCost, double minRate, double miles, int minutes);
void displayFare(int count, double miles, int minutes, double fare);

// ITER02 Prototypes
void fgetsRemoveNewLine(char* input);
bool scanDouble(char* input, double* num);
char getYorN(char* yesChars, char* noChars);
bool adminLogin(const char* correctID, const char* correctPassCode, int tries);
void setUpRideShare(RideShare* rideSharePtr, size_t numCategories, size_t numRows, double min, double max);
void displayRideShare(const RideShare* rideSharePtr);

void displayRatings(const unsigned int survey[][SURVEY_CATEGORIES], const char* surveyCategories[], size_t numRiders, size_t numCategories);
void displayCategories(const char* categories[], size_t numCategories);
void getRatings(unsigned int rideSurvey[][SURVEY_CATEGORIES], const char* surveyCategories[], size_t rider, size_t numCategories, int min, int max);
void calculateCategoryAverages(const unsigned int rideSurvey[][SURVEY_CATEGORIES], double categoryAverages[], size_t numRiders, size_t numCategories);
void displayAverages(const double categoryAverages[], const char* surveyCategories[], size_t numCategories);
void riderMode(RideShare* rideSharePtr, int sentinel, const char* surveyCategories[], size_t riders, size_t categories,
    char* yesChars, char* noChars, int minMiles, int maxMiles, int minRating, int maxRating, double minMinuteFactor, double maxMinuteFactor); //Modified for ITER03
void displaySummary(RideShare* rideSharePtr, const char* surveyCategories[], size_t categories);

// ITER03 Prototypes
void insertRideShare(RideShare** headRideSharePtr, size_t numCategories, size_t numRows, double min, double max);
RideShare* findRideShare(RideShare* headRideSharePtr, const char* name);
void freeLinkedList(RideShare** headRideSharePtr);
int stringCompare(const char* string1, const char* string2);
void displayListRideShares(const RideShare* rideSharePtr);
void displayListRatings(const RideShare* headRideSharePtr, const char* surveyCategories[], size_t numCategories);
void displayListSummary(RideShare* headRideSharePtr, const char* surveyCategories[], size_t categories);
void writeAveragesToFile(FILE* reportFile, const double categoryAverages[], const char* surveyCategories[], size_t numCategories);
void writeReportToFile(FILE* reportFile, const RideShare* rideSharePtr, const double categoryAverages[], const char* surveyCategories[], size_t numCategories);
void createFilePath(char* path, const char* filePath, const char* organizationName, size_t sizeOfPath);
void writeReportFiles(const char* filePath, const RideShare* headRideSharePtr, const char* surveyCategories[], size_t categories);


/*
* Main function, simulates rideshare setup and app running collecting information from multiple users/rides
* Parameters: None/void
* Return: integer value 0 meaning program sucessfully ran
*/
int main(void)
{
    // Initialize the adress of the head of the rideShare linked list to Null
    RideShare* headRideSharePtr = NULL;

    // Set seed for random number generation
    srand((unsigned int)time(NULL));

    // first admin login, if failed the program will end
    if (adminLogin(CORRECT_ID, CORRECT_PASSCODE, LOGIN_MAX_ATTEMPTS))
    {
        do
        {
            // Set up the ride share information
            insertRideShare(&headRideSharePtr, SURVEY_CATEGORIES, SURVEY_RIDER_ROWS, MIN_SETUP, MAX_SETUP);
            puts("\nDo you want to add another rideshare, y or n?");
        } while (strchr(YES, getYorN(YES, NO)) != NULL);


        // Display information of all rideshares
        puts("");
        displayListRideShares(headRideSharePtr);

        // Enter rider mode
        riderMode(headRideSharePtr, SENTINAL_NEG1, surveyCategories, SURVEY_RIDER_ROWS, SURVEY_CATEGORIES, YES, NO,
            MIN_MILES, MAX_MILES, MIN_RATING, MAX_RATING, MIN_RAND_MINUTES_FACTOR, MAX_RAND_MINUTES_FACTOR);

        // display summary after rider mode ends
        displayListSummary(headRideSharePtr, surveyCategories, SURVEY_CATEGORIES);
        // Write reports to files for each rideshare
        writeReportFiles(RIDESHARE_FOLDER, headRideSharePtr, surveyCategories,SURVEY_CATEGORIES);
    }

    // free the the list of rideShares before ending the program
    freeLinkedList(&headRideSharePtr);
    puts("Exiting RideShare Program");
    return 0;
} //main

/*
* Returns only valid input from the user based on the min and max values inclusively and sentinel value
* Parameters:
 double min - minimum value input can be
 double max - maximum value input can bet
 int sentinel - sentinel value to be checked for each input
* Returns: An double representing a valid number based in the min and max
*/
double getValidDoubleSentinel(double min, double max, int sentinel)
{
    bool validInput = false;
    bool validDouble = false;
    double number = 0;
    char input[STRING_LENGTH] = { '\0' };

    // Repeat prompt for input from user until valid input or sentinel value is entered
    while (validInput == false)
    {
        // Read a string to input removing the new line character and then read and validate it as a double
        fgetsRemoveNewLine(input);
        validDouble = scanDouble(input, &number);

        // Display errors based off type of invalid input made by the user
        if (validDouble == false)
        {
            printf("%s\n", "Error: Not a double value. Please enter the value again.");
        }
        else if ((number > max || number < min) & (number != sentinel))
        {
            printf("Error: Not within %.2lf and %.2lf. Please enter the value again.\n", min, max);
        }
        else
        {
            validInput = true;
        }
    }
    return number;
} // getValidDoubleSentinel

/*
* Same as getValidDoubleSentinel, obtains a double input from user between a min and max but doesn't check for a sentinel value
* Parameters:
 double min - minimum value input can be
 double max - maximum value input can be
* Return: valid double value between a min and max
*/
double getValidDouble(double min, double max)
{
    bool validInput = false;
    bool validDouble = false;
    double number = 0;
    char input[STRING_LENGTH] = { '\0' };

    // Repeat prompt for input from user until valid input or sentinel value is entered
    while (validInput == false)
    {
        // Read a string to input removing the new line character and then read and validate it as a double
        fgetsRemoveNewLine(input);
        validDouble = scanDouble(input, &number);

        // Display errors based off type of invalid input made by the user
        if (validDouble == false)
        {
            puts("Please enter the value again:");
        }
        else if ((number > max || number < min))
        {
            printf("Error: Not within %.2lf and %.2lf. Please enter the value again.\n", min, max);
        }
        else
        {
            validInput = true;
        }
    }
    return number;
} // getValidDouble

/*
* Generate random number between a min and a max
* Parameters:
 int min - min value of random number
 int max - max value of random number
* Returns: An double representing a valid number based in the min and max
*/
int calculateRandomNumber(int min, int max)
{
    int randomNum = min + (rand() % (max - min + 1));
    return randomNum;
} // calculateRandomNumber

/*
* Calculates and returns rider fare
* Parameters:
 double base – A flat fee charged at the beginning of every ride
 double minuteCost – How much you are charged for each minute you are inside the ride
 double mileCost – How much you are charged for each mile of the ride
 double minRate- minimum charge for any ride
 int  minutes - number of minutes of ride
 double miles - ride distance
* Returns: A double representing the fare charge
*/
double calculateFare(double baseCost, double minuteCost, double mileCost, double minRate, double miles, int minutes)
{
    // Initialize fare to the calculated cost of the ride
    double fare = baseCost + (minutes * minuteCost) + (miles * mileCost);

    // If the fare is below the min rate, set the fare to the minimum rate
    if (fare < minRate)
    {
        fare = minRate;
    }
    return fare;
} // calculateFare

/*
* Prints the riders, miles, minutes and fare
 Can be used for one rider or for the summary of all rides
* Parameters:
 int count - count of riders
 double miles - number of miles traveled
 int minutes - number of minutes ride will take
 double fare - cost of ride
* Returns: Nothing
*/
void displayFare(int count, double miles, int minutes, double fare)
{
    printf("\n%s %s     %s   %s\n", "Rider(s)", "Number of Miles", "Number of Minutes", "Ride Fare Amount");
    printf("%d        %.1lf                 %d                   $%.2lf\n\n", count, miles, minutes, fare);
} //displayFare

/*
* Removes the newline character stored by fgets
* Parameters:
 char* input - pointer character array to store the input recieved
* Return: Nothing
*/
void fgetsRemoveNewLine(char* input)
{
    // Get a string of a length of STRING_LENGTH from the standard input stream
    fgets(input, STRING_LENGTH, stdin);
    // Check if the last character is newline then change it to a null character
    if (input[strlen(input) - 1] == '\n')
    {
        input[strlen(input) - 1] = '\0';
    }
    else
    {
        puts("input too long!");
    }
} // fegetsRemoveNewLine

/*
* This function replaces scanf in order to read a double input
* Parameters:
 char* input - pointer to an array of characters represeting the input made by a user
 double* numPtr - pointer to variable to store input if the input was valid
* Return: boolean value true or false whether or not a valid double was read by the function
*/
bool scanDouble(char* input, double* numPtr)
{
    // Sets errn to 0 each time scanDouble is called
    // errno is automatically changed if an error occurs while the program is running
    errno = 0;
    char* end = NULL;
    bool validDoubleRead = false;

    // Converts string to double storing result in numTest and sets char pointer end to the end of 
    // read values in the input string
    double numTest = strtod(input, &end);

    // Check if the address of input is equal to adress of end, meaning no numbers were read
    if (input == end)
    {
        fprintf(stderr, "Error: %s is not a decimal number\n", input);
    }
    // Check if the end pointer doesn't point to a null character, meaning extra characters were entered after the number
    else if ('\0' != *end)
    {
        fprintf(stderr, "Error: %s has extra characters at end of input: %s\n", input, end);
    }
    // Check to see if errno was changed to be ERANGE indicating a range error, meaning the input was out of bounds of double data type
    else if (errno == ERANGE)
    {
        fprintf(stderr, "Error: %s is out of range\n", input);
    }
    // All checks passed, valid input was made
    else
    {
        validDoubleRead = true;
        *numPtr = numTest;
    }

    return validDoubleRead;
} // scanDouble

/*
* Gets a y/Y or n/N input from the user
* Parameter: None
* Return: character value Y/y or N/n
*/
char getYorN(char* yesChars, char* noChars)
{
    char input[STRING_LENGTH] = { '\0' };
    bool isValidChoice = false;

    puts("Enter y/Y or n/N representing yes or no:");
    while (false == isValidChoice)
    {
        fgetsRemoveNewLine(input);
        // Check to make sure only a single character was entered, and if it was a character representing yes or no
        if (strlen(input) != 1 || (strchr(yesChars, *input) == NULL && strchr(noChars, *input) == NULL))
        {
            puts("You did not enter a y or n. Please try again:");
        }
        else
        {
            isValidChoice = true;
        }
    }

    // Since input was stored as array only the first value is returned (there should not be any other characters in the array)
    return *input;
} // getYorN

/*
* Function to get admin Login of id and password to verify user as owner/admin
* Parameters:
 const char* correctID - pointer to correct id to be checked against attempted id
 const char* correctPassCode - pointer to correct passcode to be checked against attempted passcode
 int tries - number of tries before user is locked out of login
 * Return: boolean representing whether login was sucessful or not
 */
bool adminLogin(const char* correctID, const char* correctPassCode, int tries)
{
    bool loggedIn = false;
    char inputID[STRING_LENGTH] = { '\0' };
    char inputPass[STRING_LENGTH] = { '\0' };

    puts("Admin Login");
    // While log in is not successful and the tries left are greater than 0, prompt log in ID and Passcode
    while (false == loggedIn && tries > 0)
    {
        puts("Enter your Admin id:");
        fgetsRemoveNewLine(inputID);
        puts("Enter your Admin passcode:");
        fgetsRemoveNewLine(inputPass);
        if (strcmp(inputID, correctID) == 0 && strcmp(inputPass, correctPassCode) == 0)
        {
            puts("Valid admin login.\n");
            loggedIn = true;
        }
        else
        {
            puts("Incorrect ID or Password, please try again.\n");
        }
        tries--;
    }
    return loggedIn;
} // adminLogin

/*
* This function prompts an admin user for details of the rideshare to be used in rider mode
* Parameters:
 RideShare* rideSharePtr - a structure to contain the details about the rideshare app (fare, costs, flat rate, name, etc)
 double min - minimum value for setup
 double max - maximum value for setup
* Return: Nothing
*/
void setUpRideShare(RideShare* rideSharePtr, size_t numCategories, size_t numMaxRiders, double min, double max)
{
    // Initialize all rideshare values for setup of rideshare
    // ride calculation values
    rideSharePtr->baseFare = 0;
    rideSharePtr->costPerMinute = 0;
    rideSharePtr->costPerMile = 0;
    rideSharePtr->minFlatRate = 0;
    // Initialize organization name to be filled with null characters
    strncpy(rideSharePtr->organizationName, "\0", STRING_LENGTH);
    // current rider amounts
    rideSharePtr->fare = 0;
    rideSharePtr->miles = 0;
    rideSharePtr->minutes = 0;
    // Totals of all drivers
    rideSharePtr->totalFare = 0;
    rideSharePtr->totalMiles = 0;
    rideSharePtr->totalMinutes = 0;
    rideSharePtr->riderCount = 0;
    rideSharePtr->surveyCount = 0;
    // Survey data arrays
    // Initialized arrays with a for loop with the outside loop through columns since both
    // arrays share the same number of categories
    for (size_t col = 0; col < numCategories; col++)
    {
        for (size_t row = 0; row < numMaxRiders; row++)
        {
            rideSharePtr->riderSurveys[row][col] = 0;
        }
        rideSharePtr->surveyAverages[col] = 0;
    }
    // random min and max values
    rideSharePtr->randMin = 0;
    rideSharePtr->randMax = 0;


    // Setup rideshare information from admin input
    puts("Enter the base fare:");
    rideSharePtr->baseFare = getValidDouble(min, max);
    puts("Enter the cost per minute:");
    rideSharePtr->costPerMinute = getValidDouble(min, max);
    puts("Enter the cost per mile: ");
    rideSharePtr->costPerMile = getValidDouble(min, max);
    puts("Enter the minimum flat rate: ");
    rideSharePtr->minFlatRate = getValidDouble(min, max);
    puts("Enter the organization name: ");
    fgetsRemoveNewLine(rideSharePtr->organizationName);
} // setUpRideShare

/*
* Function to display the different details of the rideshare app
* Parameters:
 const RideShare* rideSharePtr - structure containing the details of the rideshare app to be read
* Return: Nothing
*/
void displayRideShare(const RideShare* rideSharePtr)
{
    puts("Ride Share Information:");
    printf("%s\n", rideSharePtr->organizationName);
    printf("baseFare = %.2lf\n", rideSharePtr->baseFare);
    printf("costPerMinute = %.2lf\n", rideSharePtr->costPerMinute);
    printf("costPerMile = %.2lf\n", rideSharePtr->costPerMile);
    printf("minFlatRate = %.2lf\n\n", rideSharePtr->minFlatRate);
} //displayRideShare

/*
* Displays current ratings to the user
* Parameters:
 const int survey[][SURVEY_CATEGORIES] - survey results to be displayed to user
 const char* surceyCategories[] - categories of the survey
 size_t riders - number of riders who have taken survey
 size_t categories - number of categories in survey
* Return: Nothing
*/
void displayRatings(const unsigned int survey[][SURVEY_CATEGORIES], const char* surveyCategories[], size_t numRiders, size_t numCategories)
{
    // Check to make sure surveys were entered before displaying any
    if (numRiders != 0)
    {
        displayCategories(surveyCategories, numCategories);
        // for each rider in the rideSurvey print out the results of their survey
        for (size_t rider = 0; rider < numRiders; rider++)
        {
            printf("%s %zu:", "Survey", rider + 1);
            for (size_t category = 0; category < numCategories; category++)
            {
                printf("        \t%d        ", survey[rider][category]);
            }
            puts("");
        }
    }
    else
    {
        puts("No surveys were taken!");
    }

    puts("");
} // displayRatings

/*
* Display the categories of the survey
* Parameters:
 const char* categories[] - categories in survey to display
 size_t numCategories - number of categories in the survey
* Return: Nothing
*/
void displayCategories(const char* categories[], size_t numCategories)
{
    //loop to display each category horizontally
    printf("%s", "Rating Categories:");
    for (size_t surveyCategory = 0; surveyCategory < numCategories; ++surveyCategory)
    {
        printf("\t%zu.%s\t", surveyCategory + 1, categories[surveyCategory]);
    }
    puts(""); // start new line of output
} // displayCategories

/*
* Gets ratings from current rider between a min and max value
* Parameters:
 unsigned int rideSurvey[][SURVEY_CATEGORIES] - Array to store ratings of rider
 const char* surveyCategories[] - categories of the survey
 size_t rider - current rider
 size_t numCategories - number of categories in survey
 int min - minimum rating
 int max - maximum rating
* Return: nothing
*/
void getRatings(unsigned int rideSurvey[][SURVEY_CATEGORIES], const char* surveyCategories[], size_t rider, size_t numCategories, int min, int max)
{
    // for each category in rideSurvey prompt rating for the current category
    for (size_t category = 0; category < numCategories; category++)
    {
        printf("%s\n", "Enter your rating for");
        printf("%zu. %s\n", (category + 1), surveyCategories[category]);

        rideSurvey[rider][category] = (int)getValidDouble(min, max);
        puts("");
    }
} // getRatings

/*
* Calculate the averages for each category in the survey
* Parameters:
 const unsigned int rideSurvey[][SURVEY_CATEGORIES] - survey ratings to be averaged
 double categoryAverages[] - Array to store averages in
 size_t numRiders - number of riders who have taken survey
 size_t numCategories - number of categories in the survey
* Return: Nothing
*/
void calculateCategoryAverages(const unsigned int rideSurvey[][SURVEY_CATEGORIES], double categoryAverages[], size_t numRiders, size_t numCategories)
{
    // For each category add up all the scores and divide them by the number of riders to find average
    for (size_t category = 0; category < numCategories; category++)
    {
        double categoryAverage = 0;
        for (size_t rider = 0; rider < numRiders; rider++)
        {
            categoryAverage += rideSurvey[rider][category];
        }
        categoryAverage /= numRiders;

        //Set average for category in categoryAverages array
        categoryAverages[category] = categoryAverage;
    }
} // calculateCategoryAverages

/*
* Display the averages of the survey
* Parameters:
 const double categoryAverages[] - Averages of each category
 const char* surveyCategories[] - categories of survey
 size_t numCategories - number of categories in survey
* Return: Nothing
*/
void displayAverages(const double categoryAverages[], const char* surveyCategories[], size_t numCategories)
{
    displayCategories(surveyCategories, numCategories);
    printf("%s", "Survey Averages:");
    // for each category print the average
    for (size_t category = 0; category < numCategories; category++)
    {
        printf("    \t   %.1lf          ", categoryAverages[category]);
    }
    puts("");
} // displayAverages

/*
* Rider mode, Displays rideshare ratings before prompting user for whether they wish to take a ride
 and how many miles the ride will be if they do take the ride.
 Then they will be asked if they want to take a survey and rate their experience''
* Parameters:
 RideShare* rideShare - structure containing information about rideshare
* Return: Nothing
*/
void riderMode(RideShare* headRideSharePtr, int sentinel, const char* surveyCategories[], size_t riders, size_t categories,
    char* yesChars, char* noChars, int minMiles, int maxMiles, int minRating, int maxRating, double minMinuteFactor, double maxMinuteFactor)
{
    // Pointer to store adress of rideshare selected by user
    RideShare* selectedRideSharePtr = NULL;
    bool riderMode = true;
    // Repeatedly take input for UCCS Ride Share until the sentinal value is entered
    do
    {
        // Display each rideshare to user and ask them to select one until valid selection is made
        do
        {
            displayListRatings(headRideSharePtr, surveyCategories, categories);

            puts("Enter the name of ride share you wish to ride:");
            char selection[STRING_LENGTH] = "\0";
            fgetsRemoveNewLine(selection);
            // Find a rideShare with the same name
            selectedRideSharePtr = findRideShare(headRideSharePtr, selection);
        } while (selectedRideSharePtr == NULL);

        printf("\n%s ", "Enter the number of miles to your destination:");
        selectedRideSharePtr->miles = getValidDoubleSentinel(minMiles, maxMiles, sentinel);

        // check to make sure the sentinel value wasn't entered to end the program
        if (selectedRideSharePtr->miles != sentinel)
        {
            // Generatre random number of minutes based off number of miles and min and max minute factor
            selectedRideSharePtr->randMin = (int)(minMinuteFactor * selectedRideSharePtr->miles);
            selectedRideSharePtr->randMax = (int)(maxMinuteFactor * selectedRideSharePtr->miles);

            selectedRideSharePtr->minutes = calculateRandomNumber(selectedRideSharePtr->randMin, selectedRideSharePtr->randMax);

            // Calculate fare based of number of miles and number of minutes
            selectedRideSharePtr->fare = calculateFare(selectedRideSharePtr->baseFare, selectedRideSharePtr->costPerMinute, selectedRideSharePtr->costPerMile,
                selectedRideSharePtr->minFlatRate, selectedRideSharePtr->miles, selectedRideSharePtr->minutes);

            // Increment totals and counters
            selectedRideSharePtr->totalMiles += selectedRideSharePtr->miles;
            selectedRideSharePtr->totalMinutes += selectedRideSharePtr->minutes;
            selectedRideSharePtr->totalFare += selectedRideSharePtr->fare;
            selectedRideSharePtr->riderCount++;

            printf("\n%s\n", "Current Ride Information");
            displayFare(selectedRideSharePtr->riderCount, selectedRideSharePtr->miles, selectedRideSharePtr->minutes, selectedRideSharePtr->fare);

            // Only ask for ratings from user if there are rows left in survey array
            if (selectedRideSharePtr->surveyCount < riders)
            {
                puts("Do you want to rate your ride share experience?");
                // Check if y or n input is y/Y indicating that the user wants to take the survey
                if (strchr(yesChars, getYorN(yesChars, noChars)) != NULL)
                {
                    getRatings(selectedRideSharePtr->riderSurveys, surveyCategories, selectedRideSharePtr->surveyCount, categories,
                        minRating, maxRating);
                    selectedRideSharePtr->surveyCount++;
                }
                else
                {
                    puts("Thanks for riding with us!\n");
                }
            }
        }
        // Admin sucessfully logs in and shutsdown rider mode
        else if (adminLogin(CORRECT_ID, CORRECT_PASSCODE, LOGIN_MAX_ATTEMPTS))
        {
            puts("Admin shutdown. Exiting Ride share mode.");
            riderMode = false;
        }
    } while (riderMode);
} // riderMode

/*
* Displays a summary of the ride share app
* Parameters:
 RideShare* rideSharePtr - pointer to a rideshare structure containing information about the rideshare
 const char* surveyCategories[] - Categories of survey to print
 size_t categories - number of categories in survey
* Return: Nothing
*/
void displaySummary(RideShare* rideSharePtr, const char* surveyCategories[], size_t categories)
{
    // Check to make sure riders rode before rider mode was shutdown
    printf("%s Summary report\n", rideSharePtr->organizationName);
    if (rideSharePtr->riderCount != 0)
    {
        displayFare(rideSharePtr->riderCount, rideSharePtr->totalMiles, rideSharePtr->totalMinutes, rideSharePtr->totalFare);

        // Check to make sure surveys were entered
        if (rideSharePtr->surveyCount != 0)
        {
            puts("Survey Category Rating Averages");
            calculateCategoryAverages(rideSharePtr->riderSurveys, rideSharePtr->surveyAverages, rideSharePtr->surveyCount, categories);
            displayAverages(rideSharePtr->surveyAverages, surveyCategories, categories);
        }
        else
        {
            printf("No surveys were taken for %s.\n", rideSharePtr->organizationName);
        }
    }
    else
    {
        printf("There were no rides taken for %s.\n", rideSharePtr->organizationName);
    }
    puts("");
} // displaySummary

/*
* Insert a new rideshare to the linked list in the proper order (Alphabetically by organization name)
* Parameters:
 RideShare** headRideSharePtr - double ptr to the adress of an adress of the head rideShare,
needed incase the adress of the head rideshare needs to be changed
* Return: Nothing
*/
void insertRideShare(RideShare** headRideSharePtr, size_t numCategories, size_t numRows, double min, double max)
{
    // Allocate enough memory to store a RideShare structure on the heap returning an adress to newRideSharePtr if sucessful
    RideShare* newRideSharePtr = malloc(sizeof(RideShare));

    // Sucessful allocation of memory for a new RideShare
    if (newRideSharePtr != NULL)
    {
        // Setup the rideshare initializing it's members and getting initial values for the costs
        setUpRideShare(newRideSharePtr, numCategories, numRows, min, max);
        // Initialize the nextRidesharePtr to be null
        newRideSharePtr->nextRideShare = NULL;

        // Initialize previousPtr to keep track of previous RideShare in linked list
        RideShare* previousPtr = NULL;
        // Initialize currentPtr to keep track of current rideShare starting with headRideSharePtr
        RideShare* currentPtr = *headRideSharePtr;

        // While the current pointer is not null either meaning the head is not initialized yet or the end of the list
        // has been reached iterate through the list until the proper place to insert the Rideshare is found
        while (currentPtr != NULL && stringCompare(currentPtr->organizationName, newRideSharePtr->organizationName) < 0)
        {
            // Change the address of the previous ptr to the current ptr
            previousPtr = currentPtr;
            // Move to the next rideshare in the linked list
            currentPtr = currentPtr->nextRideShare;
        }

        // if previous pointer is null, a new head should be assigned meaning there are no more elements in linked list to traverse
        if (previousPtr == NULL)
        {
            // Make the newRideSharePtrr the headRideSharePtr meaning it is ordered before all other rideshares in the linked list
            *headRideSharePtr = newRideSharePtr;
        }
        // Otherwise set the ptr to be the next rideShare in the linked list linking the previous Rideshare to the new one
        else
        {
            previousPtr->nextRideShare = newRideSharePtr;
        }

        // connect the linked list together
        newRideSharePtr->nextRideShare = currentPtr;
    }
    // The adress returned by malloc was null meaning no memory was allocated on the heap
    else
    {
        printf("Not enough memory to create a new rideShare");
    }
} // insertRideShare

/*
* Find a rideshare of a certain name
* Parameters:
 RideShare* headRideSharePtr - Ptr to adress of headRideShare so we can iterate through linked list of rideshares
 RideShare** rideSharePtr - Ptr to address to be changed to found rideshare
* Return: Address of rideshare if found, Null if no rideshare was found with name entered
*/
RideShare* findRideShare(RideShare* headRideSharePtr, const char* name)
{
    RideShare* currentRideSharePtr = headRideSharePtr;
    RideShare*  selectedRideSharePtr = NULL;

    // Iterate through all rideshares displaying each one's survey results until the last rideshare is read indicated
    // by the nextRideShare pointer being NULL
    while (currentRideSharePtr != NULL && selectedRideSharePtr == NULL)
    {
        // If the comparison between the input name and name of rideShare is 0 then the rideshare was found
        if (stringCompare(currentRideSharePtr->organizationName, name) == 0)
        {
            // Assign the address of the ptr to store the selected adress
            selectedRideSharePtr = currentRideSharePtr;
            printf("%s selected!\n", name);
        }

        currentRideSharePtr = currentRideSharePtr->nextRideShare;
    }
    // If no rideshare was found meaning the found selectedRideSharePtr 
    if (selectedRideSharePtr == NULL)
    {
        puts("\nError: the ride share you entered doesn't exist.\n");
    }

    return selectedRideSharePtr;
} // findRideShare

/*
* Free all nodes of a rideShare linked list
* Parameters:
* RideShare ** headRideSharePtr - double ptr to head of rideShare program of the linked list to be freed
* Return: Nothing
*/
void freeLinkedList(RideShare** headRideSharePtr)
{
    RideShare* currentPtr = *headRideSharePtr;
    RideShare* nextNodePtr = NULL;

    // Iterate through all RideShare's in the linked list and free their memory
    while (currentPtr != NULL)
    {
        nextNodePtr = currentPtr->nextRideShare;
        free(currentPtr);
        currentPtr = nextNodePtr;
    }

    *headRideSharePtr = NULL;
} // freeLinkedList

/*
* Compare two strings independently of their case
* Parameters:
 const char* string1 - First string to be compared
 const char* string2 - Second string to be compared
* Return: Integer result of comparing the 2 strings alphabetically
*/
int stringCompare(const char* string1, const char* string2)
{
    char string1Copy[STRING_LENGTH] = "";
    char string2Copy[STRING_LENGTH] = "";
    // Copy both strings into the array of characters so they can be modified and compared.
    strncpy(string1Copy, string1, STRING_LENGTH);
    strncpy(string2Copy, string2, STRING_LENGTH);

    // convert both strings to upperCase before comparison.
    for (size_t character = 0; character < strlen(string1); character++)
    {
        string1Copy[character] = tolower(string1[character]);
    }
    for (size_t character = 0; character < strlen(string2); character++)
    {
        string2Copy[character] = tolower(string2[character]);
    }

    // return the result of comparing the 2 strings.
    return strcmp(string1Copy, string2Copy);
} // stringCompare

/*
* Displays all the details of all rideshares within the rideshare linked list
* Parameters:
 const RideShare* headRideSharePtr - ptr to adress of headRideSharePtr, constant as nothing needs to be modified
* Return: Nothing
*/
void displayListRideShares(const RideShare* headRideSharePtr)
{
    const RideShare* currentRideShare = headRideSharePtr;
    // Iterate through all rideshares displaying each until the last rideshare is read indicated
    // by the nextRideShare pointer being NULL
    while (currentRideShare != NULL)
    {
        displayRideShare(currentRideShare);
        currentRideShare = currentRideShare->nextRideShare;
    }
} // displayListRideShares

/*
* Displays all the ratings of all rideshares within the linked list
* Parameters:
 const RideShare* headRideSharePtr - ptr to adress of headRideSharePtr, constant as nothing needs to be modified
 const char* surveyCategories[] - cateogories of survey to be displayed
 size_t numCategories - number of categories in survey
* Return: Nothing
*/
void displayListRatings(const RideShare* headRideSharePtr, const char* surveyCategories[], size_t numCategories)
{
    const RideShare* currentRideShare = headRideSharePtr;
    // Iterate through all rideshares displaying each until the last rideshare is read indicated
    // by the nextRideShare pointer being NULL
    while (currentRideShare != NULL)
    {
        printf("RideShare Organization %s Ratings:\n", currentRideShare->organizationName);
        displayRatings(currentRideShare->riderSurveys, surveyCategories, currentRideShare->surveyCount, numCategories);
        currentRideShare = currentRideShare->nextRideShare;
    }
} // displayListRatings

/*
* Displays all summaries of all rideshares within the linked list after the program ends
* Parameters:
 RideShare* headRideSharePtr - ptr to adress of headRideSharePtr
 const char* surveyCategories[] - cateogories of survey to be displayed
 size_t numCategories - number of categories in survey
* Return: Nothing
*/
void displayListSummary(RideShare* headRideSharePtr, const char* surveyCategories[], size_t categories)
{
    RideShare* currentRideShare = headRideSharePtr;
    // Iterate through all rideshares displaying each until the last rideshare is read indicated
    // by the nextRideShare pointer being NULL
    while (currentRideShare != NULL)
    {
        displaySummary(currentRideShare, surveyCategories, categories);
        currentRideShare = currentRideShare->nextRideShare;
    }
} // displayListSummary

/*
* Write a report to the file stream including a summary report of the rideshare while it was running and the averagr atingd
* Parameters:
 FILE* reportFile - file stream to write to
 const RideShare* rideSharePtr - ptr to the rideshare being printed
 const double categoryAverages[] - Averages of the rideshare's ratings
 const char* surveyCategories[] - categories of suvery to write to file
 size_t numCategories - Number of categories of survey to write to file
* Return: Nothing
*/
void writeReportToFile(FILE* reportFile, const RideShare* rideSharePtr, const double categoryAverages[], const char* surveyCategories[], size_t numCategories)
{
    // Check to make sure riders rode on the rideshare before writing report
    if (rideSharePtr->riderCount != 0)
    {
        fprintf(reportFile, "%s Summary report\n", rideSharePtr->organizationName);
        fprintf(reportFile, "\n%s %s     %s   %s\n", "Riders", "Number of Miles", "Number of Minutes", "Ride Fare Amount");
        fprintf(reportFile, "%d        %.1lf                 %d                   $%.2lf\n\n",
            rideSharePtr->riderCount, rideSharePtr->totalMiles, rideSharePtr->totalMinutes, rideSharePtr->totalFare);

        // Check to make sure surveys were entered
        if (rideSharePtr->surveyCount != 0)
        {
            // Write the averages of the rideshare ratings to the reportFile
            fputs("Survey Category Rating Averages\n", reportFile);
            writeAveragesToFile(reportFile, rideSharePtr->surveyAverages, surveyCategories, numCategories);
        }
        else
        {
            fprintf(reportFile, "No surveys were taken for %s.\n", rideSharePtr->organizationName);
        }
    }
    else
    {
        fprintf(reportFile, "There were no rides taken for %s.\n", rideSharePtr->organizationName);
    }
    fputs("", reportFile);
} // writeFareToFile

/*
* Write the average ratings of a rideshare organization to a file
* Parameters:
 FILE* reportFile - file stream to write to
 const double categoryAverages[] - averages of survey to write to file
 const char* surveyCategories[] - categories of survey
 size_t numCategories - number of categories in survey
* Return: Nothing
*/
void writeAveragesToFile(FILE* reportFile, const double categoryAverages[], const char* surveyCategories[], size_t numCategories)
{
    //Write the cateories of the survey to the file
    fprintf(reportFile, "%s", "Rating Categories:");
    for (size_t surveyCategory = 0; surveyCategory < numCategories; ++surveyCategory)
    {
        fprintf(reportFile, "\t%zu.%s\t", surveyCategory + 1, surveyCategories[surveyCategory]);
    }
    fputs("", reportFile); // start new line of output

    fprintf(reportFile, "\n%s", "Survey Averages:");
    // for each category print the average
    for (size_t category = 0; category < numCategories; category++)
    {
        fprintf(reportFile, "    \t   %.1lf          ", categoryAverages[category]);
    }
    fputs("", reportFile); // start new line of output
} // writeAveragesToFile

/*
* Create a path to a file using the name of the organization
* Parameters:
 char* path - Location of the file path being created
 const char* filePath - Folder path of where the file will be located
 const char* organizationName - organization name to be copied into the file path
 size_t sizeOfPath - size of the path character array in bytes
* Return: Nothing
*/
void createFilePath(char* path, const char* filePath, const char* organizationName, size_t sizeOfPath)
{

    char name[STRING_LENGTH] = "";

    // copy the filePath to the path character array
    strncpy(path, filePath, STRING_LENGTH);
    // Copy the name to the character arry
    strncpy(name, organizationName, sizeof(name));
    // Replace any spaces with a underscore
    for (size_t character = 0; character < strlen(name); character++)
    {
        if (name[character] == ' ')
        {
            name[character] = '_';
        }
    }

    // Check if the length of the path with the length of the name is greater than the max size of the path
    if (sizeOfPath < strlen(path) + strlen(name))
    {
        printf("File path too long for %s!\n", organizationName);
    }
    // String length of path and name was below STRING LENGTH
    else
    {
        // add the name of the current organization and .txt to the path to get the file path for the report
        strncpy(path + strlen(path), name, sizeOfPath - strlen(path));
        strncpy(path + strlen(path), ".txt", sizeOfPath - strlen(path));
    }
} // createFilePath

/*
* Write a seperate report for each rideshare to a file with the same name as the organization name
* Prameters:
 const char* path - Path of where to write the files to
 const RideShare* headRideSharePtr - Ptr to the head of the linkedlist of rideshares
 const char* surveyCategories[] - categories of survey
 size_t categories - number of categories in survey
* Return: Nothing 
*/
void writeReportFiles(const char* filePath, const RideShare* headRideSharePtr, const char* surveyCategories[], size_t categories)
{
    char path[STRING_LENGTH] = "";
    
    const RideShare* currentRideShare = headRideSharePtr;

    // Iterate through all rideshares in the linked list until the end is found (indicated by a Null pointer)
    while (currentRideShare != NULL)
    {
        createFilePath(path, filePath, currentRideShare->organizationName, sizeof(path));

        // Open the file at the path for writing
        FILE* reportFile = fopen(path, "w");

        if (reportFile != NULL)
        {
            // write the report
            writeReportToFile(reportFile, currentRideShare, currentRideShare->surveyAverages, surveyCategories, categories);

            // Close the input file
            fclose(reportFile);
        }
        else
        {
            puts("File path failed to open.");
        }
        // Move to next rideshare in linked list
        currentRideShare = currentRideShare->nextRideShare;
    }
} // writeReportFiles