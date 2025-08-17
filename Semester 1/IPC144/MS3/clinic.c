/*/////////////////////////////////////////////////////////////////////////
                        Assignment 1 - Milestone 3
Full Name  : Khoa Nguyen Kim
Student ID#: 104574231
Email      : kknguyen8@myseneca.ca
Section    : ZII

Authenticity Declaration:
I declare this submission is the result of my own work and has not been
shared with any other student or 3rd party content provider. This submitted
piece of work is entirely of my own creation.
/////////////////////////////////////////////////////////////////////////*/

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <string.h>


// include the user library "core" so we can use those functions
#include "core.h"
// include the user library "clinic" where the function prototypes are declared
#include "clinic.h"


//////////////////////////////////////
// DISPLAY FUNCTIONS
//////////////////////////////////////

// !!! DO NOT MODIFY THIS FUNCTION DEFINITION !!!
// Display's the patient table header (table format)
void displayPatientTableHeader(void)
{
    printf("Pat.# Name            Phone#\n"
           "----- --------------- --------------------\n");
}

// !!! DO NOT MODIFY THIS FUNCTION DEFINITION !!!
// Displays a single patient record in FMT_FORM | FMT_TABLE format
void displayPatientData(const struct Patient* patient, int fmt)
{
    if (fmt == FMT_FORM)
    {
        printf("Name  : %s\n"
               "Number: %05d\n"
               "Phone : ", patient->name, patient->patientNumber);
        displayFormattedPhone(patient->phone.number);
        printf(" (%s)\n", patient->phone.description);
    }
    else
    {
        printf("%05d %-15s ", patient->patientNumber,
               patient->name);
        displayFormattedPhone(patient->phone.number);
        printf(" (%s)\n", patient->phone.description);
    }
}

// !!! DO NOT MODIFY THIS FUNCTION DEFINITION !!!
// Display's appointment schedule headers (date-specific or all records)
void displayScheduleTableHeader(const struct Date* date, int isAllRecords)
{
    printf("Clinic Appointments for the Date: ");

    if (isAllRecords)
    {
        printf("<ALL>\n\n");
        printf("Date       Time  Pat.# Name            Phone#\n"
               "---------- ----- ----- --------------- --------------------\n");
    }
    else
    {
        printf("%04d-%02d-%02d\n\n", date->year, date->month, date->day);
        printf("Time  Pat.# Name            Phone#\n"
               "----- ----- --------------- --------------------\n");
    }
}

// !!! DO NOT MODIFY THIS FUNCTION DEFINITION !!!
// Display a single appointment record with patient info. in tabular format
void displayScheduleData(const struct Patient* patient,
                         const struct Appointment* appoint,
                         int includeDateField)
{
    if (includeDateField)
    {
        printf("%04d-%02d-%02d ", appoint->date.year, appoint->date.month,
               appoint->date.day);
    }
    printf("%02d:%02d %05d %-15s ", appoint->time.hour, appoint->time.min,
           patient->patientNumber, patient->name);

    displayFormattedPhone(patient->phone.number);

    printf(" (%s)\n", patient->phone.description);
}


//////////////////////////////////////
// MENU & ITEM SELECTION FUNCTIONS
//////////////////////////////////////

// !!! DO NOT MODIFY THIS FUNCTION DEFINITION !!!
// main menu
void menuMain(struct ClinicData* data)
{
    int selection;

    do {
        printf("Veterinary Clinic System\n"
               "=========================\n"
               "1) PATIENT     Management\n"
               "2) APPOINTMENT Management\n"
               "-------------------------\n"
               "0) Exit System\n"
               "-------------------------\n"
               "Selection: ");
        selection = inputIntRange(0, 2);
        putchar('\n');
        switch (selection)
        {
        case 0:
            printf("Are you sure you want to exit? (y|n): ");
            selection = !(inputCharOption("yn") == 'y');
            putchar('\n');
            if (!selection)
            {
                printf("Exiting system... Goodbye.\n\n");
            }
            break;
        case 1:
            menuPatient(data->patients, data->maxPatient);
            break;
        case 2:
            menuAppointment(data);
            break;
        }
    } while (selection);
}

// !!! DO NOT MODIFY THIS FUNCTION DEFINITION !!!
// Menu: Patient Management
void menuPatient(struct Patient patient[], int max)
{
    int selection;

    do {
        printf("Patient Management\n"
               "=========================\n"
               "1) VIEW   Patient Data\n"
               "2) SEARCH Patients\n"
               "3) ADD    Patient\n"
               "4) EDIT   Patient\n"
               "5) REMOVE Patient\n"
               "-------------------------\n"
               "0) Previous menu\n"
               "-------------------------\n"
               "Selection: ");
        selection = inputIntRange(0, 5);
        putchar('\n');
        switch (selection)
        {
        case 1:
            displayAllPatients(patient, max, FMT_TABLE);
            suspend();
            break;
        case 2:
            searchPatientData(patient, max);
            break;
        case 3:
            addPatient(patient, max);
            suspend();
            break;
        case 4:
            editPatient(patient, max);
            break;
        case 5:
            removePatient(patient, max);
            suspend();
            break;
        }
    } while (selection);
}

// !!! DO NOT MODIFY THIS FUNCTION DEFINITION !!!
// Menu: Patient edit
void menuPatientEdit(struct Patient* patient)
{
    int selection;

    do {
        printf("Edit Patient (%05d)\n"
               "=========================\n"
               "1) NAME : %s\n"
               "2) PHONE: ", patient->patientNumber, patient->name);
        
        displayFormattedPhone(patient->phone.number);
        
        printf("\n"
               "-------------------------\n"
               "0) Previous menu\n"
               "-------------------------\n"
               "Selection: ");
        selection = inputIntRange(0, 2);
        putchar('\n');

        if (selection == 1)
        {
            printf("Name  : ");
            inputCString(patient->name, 1, NAME_LEN);
            putchar('\n');
            printf("Patient record updated!\n\n");
        }
        else if (selection == 2)
        {
            inputPhoneData(&patient->phone);
            printf("Patient record updated!\n\n");
        }

    } while (selection);
}


// !!! DO NOT MODIFY THIS FUNCTION DEFINITION !!!
// Menu: Appointment Management
void menuAppointment(struct ClinicData* data)
{
    int selection;

    do {
        printf("Appointment Management\n"
               "==============================\n"
               "1) VIEW   ALL Appointments\n"
               "2) VIEW   Appointments by DATE\n"
               "3) ADD    Appointment\n"
               "4) REMOVE Appointment\n"
               "------------------------------\n"
               "0) Previous menu\n"
               "------------------------------\n"
               "Selection: ");
        selection = inputIntRange(0, 4);
        putchar('\n');
        switch (selection)
        {
        case 1:
            viewAllAppointments(data);  // ToDo: You will need to create this function!
            suspend();
            break;
        case 2:
            viewAppointmentSchedule(data);  // ToDo: You will need to create this function!
            suspend();
            break;
        case 3:
            addAppointment(data->appointments, data->maxAppointments,
                           data->patients, data->maxPatient);  // ToDo: You will need to create this function!
            suspend();
            break;
        case 4:
            removeAppointment(data->appointments, data->maxAppointments,
                              data->patients, data->maxPatient);  // ToDo: You will need to create this function!
            suspend();
            break;
        }
    } while (selection);
}


// ---------------------------------------------------------------------------
// !!! INSERT/COPY YOUR MS#2 FUNCTION DEFINITIONS BELOW... !!!
// Note: Maintain the same order/sequence as it is listed in the header file
//       Properly organize/categorize any new functions accordingly
// ---------------------------------------------------------------------------


// Display's all patient data in the FMT_FORM | FMT_TABLE format
// (Copy your code from MS#2)

void displayAllPatients(const struct Patient patient[], int max, int fmt)
{
    int i;

    if (max == 0)
    {
        printf("*** No records found ***\n");
    }
    else
    {
        displayPatientTableHeader();
        for (i = 0; i < max; i++)
        {
            if (patient[i].patientNumber != 0)
            {
                displayPatientData(&patient[i], fmt);
            }
        }
        printf("\n");
    }
}

// Search for a patient record based on patient number or phone number
// (Copy your code from MS#2)

void searchPatientData(const struct Patient patient[], int max)
{
    int select = -1;
    do
    {
        printf("Search Options\n"
            "==========================\n"
            "1) By patient number\n"
            "2) By phone number\n"
            "..........................\n"
            "0) Previous menu\n"
            "..........................\n"
            "Selection: ");
        scanf("%d", &select);
        if (select == 1)
        {
            searchPatientByPatientNumber(patient, max);
            clearInputBuffer();
            suspend();
        }
        else if (select == 2)
        {
            searchPatientByPhoneNumber(patient, max);
            clearInputBuffer();
            suspend();
        }
    } while (select != 0);
    printf("\n");
}

// Add a new patient record to the patient array
// (Copy your code from MS#2)

void addPatient(struct Patient patient[], int max)
{
    int i;
    for (i = 0; i < max; i++)
    {
        if (patient[i].patientNumber == 0)
            break;
    }
    if (max > i)
    {
        patient[i].patientNumber = nextPatientNumber(patient, max);
        inputPatient(patient + i);
        printf("*** New patient record added ***\n\n");
        clearInputBuffer();
    }
    else
        printf("ERROR: Patient listing is FULL!\n\n");
}

// Edit a patient record from the patient array
// (Copy your code from MS#2)

void editPatient(struct Patient patient[], int max)
{
    int input;
    printf("Enter the patient number: ");
    scanf("%d", &input);
    int flag = findPatientIndexByPatientNum(input, patient, max);
    if (flag != -1)
    {
        printf("\n");
        menuPatientEdit(patient + flag);
    }
    else
        printf("ERROR: Patient record not found!\n\n");
}


// Remove a patient record from the patient array
// (Copy your code from MS#2)

void removePatient(struct Patient patient[], int max)
{
    int input;
    char confirm, enter;
    printf("Enter the patient number: ");
    scanf("%d", &input);
    clearInputBuffer();
    int flag = findPatientIndexByPatientNum(input, patient, max);
    if (flag != -1)
    {
        printf("\n");
        flag = findPatientIndexByPatientNum(input, patient, max);
        printf("Name  : %s\n", patient[flag].name);
        printf("Number: %05d\n", patient[flag].patientNumber);
        printf("Phone : ");
        displayFormattedPhone(patient[flag].phone.number);
        printf(" (%s)", patient[flag].phone.description);
        printf("\n");
        printf("\nAre you sure you want to remove this patient record? (y/n): ");
        int i = 1;

        do {
            scanf(" %c%c", &confirm, &enter);

            if ((confirm == 'n' || confirm == 'N') && (enter == '\n')) 
            {
                printf("Operation aborted.\n\n");
                flag = 0;
                clearInputBuffer();
            }
            else if ((confirm == 'y' || confirm == 'Y') && (enter == '\n')) 
            {
                patient[flag].patientNumber = 0;
                printf("Patient record has been removed!\n\n");
                i = 0;
            }
            else 
            {
                clearInputBuffer();
                printf("ERROR: Character must be one of [yn]: ");
            }
        } while (i);
    }
    else
        printf("\nERROR: Patient record not found!\n\n");
}

// !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
// Milestone #3 mandatory functions...
// !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!

// View ALL scheduled appointments
// Todo:

void viewAllAppointments(struct ClinicData* data) 
{
    int i, j;

    // Bubble sorting the appointments by time
    struct Appointment temp;
    for (i = data->maxAppointments - 1; i > 0; i--) 
    {
        for (j = 0; j < i; j++) 
        {
            int time1 = (data->appointments[j].date.year * 12 * 30 * 24 * 60) +
                (data->appointments[j].date.month * 30 * 24 * 60) +
                (data->appointments[j].date.day * 24 * 60) +
                (data->appointments[j].time.hour * 60) +
                data->appointments[j].time.min;

            int time2 = (data->appointments[j + 1].date.year * 12 * 30 * 24 * 60) +
                (data->appointments[j + 1].date.month * 30 * 24 * 60) +
                (data->appointments[j + 1].date.day * 24 * 60) +
                (data->appointments[j + 1].time.hour * 60) +
                data->appointments[j + 1].time.min;

            if (time1 > time2) 
            {
                temp = data->appointments[j];
                data->appointments[j] = data->appointments[j + 1];
                data->appointments[j + 1] = temp;
            }
        }
    }

    // Displaying the sorted appointments with respective patients
    displayScheduleTableHeader(NULL, 1);
    for (i = 0; i < data->maxAppointments; i++) 
    {
        for (j = 0; j < data->maxPatient; j++)
        {
            if (data->appointments[i].patientNumber && data->patients[j].patientNumber) 
            {
                if (data->appointments[i].patientNumber == data->patients[j].patientNumber) 
                {
                    displayScheduleData(&data->patients[j], &data->appointments[i], 1);
                }
            }
        }
    }
    printf("\n");
}

// View appointment schedule for the user input date
// Todo:

void viewAppointmentSchedule(struct ClinicData* data) 
{
    int maxDay = 31;
    int i, j;
    struct Date date;

    // Taking the year as input
    printf("Year        : ");
    date.year = inputIntPositive();

    // Taking the month as input
    printf("Month (1-12): ");
    date.month = inputIntRange(1, 12);

    // Taking the day as input
    printf("Day (1-");
    if (date.month == 4 || date.month == 9 || date.month == 11) 
    {
        maxDay = 30;
    }
    if (date.month == 2) 
    {
        maxDay = 28;
        if (date.year % 4 == 0) 
        {
            maxDay = 29;
        }
    }

    printf("%d)  : ", maxDay);
    date.day = inputIntRange(1, maxDay);
    printf("\n");

    // Storing all the date and time values in minutes for comparison
    for (i = 0; i < data->maxAppointments; i++) 
    {
        data->appointments[i].time.min = (data->appointments[i].date.year * 12 * 30 * 24 * 60) +
            (data->appointments[i].date.month * 30 * 24 * 60) +
            (data->appointments[i].date.day * 24 * 60) +
            (data->appointments[i].time.hour * 60) +
            data->appointments[i].time.min;
    }

    // Bubble sorting the appointments by time
    struct Appointment temp;
    for (i = data->maxAppointments - 1; i > 0; i--) 
    {
        for (j = 0; j < i; j++) {
            if (data->appointments[j].time.min > data->appointments[j + 1].time.min) {
                temp = data->appointments[j];
                data->appointments[j] = data->appointments[j + 1];
                data->appointments[j + 1] = temp;
            }
        }
    }

    // Converting total minutes back to minutes
    for (i = 0; i < data->maxAppointments; i++) 
    {
        data->appointments[i].time.min = data->appointments[i].time.min - (data->appointments[i].date.year * 12 * 30 * 24 * 60) -
            (data->appointments[i].date.month * 30 * 24 * 60) -
            (data->appointments[i].date.day * 24 * 60) -
            (data->appointments[i].time.hour * 60);
    }

    // Displaying the patients for the specified date
    displayScheduleTableHeader(&date, 0);
    for (i = 0; i < data->maxAppointments; i++) 
    {
        for (j = 0; j < data->maxPatient; j++) 
        {
            if (data->appointments[i].patientNumber && data->patients[j].patientNumber) 
            {
                if (data->appointments[i].patientNumber == data->patients[j].patientNumber &&
                    data->appointments[i].date.year == date.year &&
                    data->appointments[i].date.month == date.month &&
                    data->appointments[i].date.day == date.day) 
                {
                    displayScheduleData(&data->patients[j], &data->appointments[i], 0);
                }
            }
        }
    }

    printf("\n");
}


// Add an appointment record to the appointment array
// Todo:

void addAppointment(struct Appointment* appoint, int maxAppointments, struct Patient* patients, int maxPatients) 
{
    struct Date date;
    struct Time time;
    int maxDay = 31;
    int patientNumber, i, notAvailable = 1;

    printf("Patient Number: ");
    patientNumber = inputIntPositive();
    i = findPatientIndexByPatientNum(patientNumber, patients, maxPatients);

    if (i >= 0) {
        do
        {
            printf("Year        : ");
            date.year = inputIntPositive();

            printf("Month (1-12): ");
            date.month = inputIntRange(1, 12);

            printf("Day (1-");
            if (date.month == 4 || date.month == 9 || date.month == 11) 
            {
                maxDay = 30;
            }
            else if (date.month == 2)
            {
                maxDay = 28;
                if (date.year % 4 == 0) 
                {
                    maxDay = 29;
                }
            }

            printf("%d)  : ", maxDay);
            date.day = inputIntRange(1, maxDay);

            printf("Hour (0-23)  : ");
            time.hour = inputIntRange(0, 23);

            printf("Minute (0-59): ");
            time.min = inputIntRange(0, 59);

            int slotAvailable = 0;
            i = 0;
            for (i = 0; i < maxAppointments; i++) {
                // Checking if time slot is available
                if (date.year == appoint[i].date.year && date.month == appoint[i].date.month && date.day == appoint[i].date.day && time.hour == appoint[i].time.hour && time.min == appoint[i].time.min) 
                {
                    slotAvailable = 1;
                }
            }

            if (slotAvailable) 
            {
                printf("\nERROR: Appointment timeslot is not available!\n\n");
            }
            else 
            {
                while ((time.hour < START_HOUR || time.hour > END_HOUR) ||
                    (time.hour == END_HOUR && time.min > 0) ||
                    (time.min % MINUTE_INTERVAL != 0)) {
                    printf("ERROR: Time must be between %02d:00 and %02d:00 in %02d minute intervals.\n\n",
                        START_HOUR, END_HOUR, MINUTE_INTERVAL);
                    printf("Hour (0-23)  : ");
                    time.hour = inputIntRange(0, 23);
                    printf("Minute (0-59): ");
                    time.min = inputIntRange(0, 59);
                }
                notAvailable = 0;
            }
        } while (notAvailable);

        int available = 0;
        i = 0;
        while (available == 0 && i < maxAppointments) 
        {
            if (appoint[i].patientNumber < 1) 
            {
                available = 1;
            }
            i++;
        }
        appoint[i].date = date;
        appoint[i].time = time;
        appoint[i].patientNumber = patientNumber;

        printf("\n*** Appointment scheduled! ***\n\n");
    }
    else 
    {
        printf("\nERROR: Patient record not found!\n\n");
    }
}

// Remove an appointment record from the appointment array
// Todo:

void removeAppointment(struct Appointment* app, int maxAppointments, struct Patient* pa, int maxPatients) {
    struct Date date;
    int index, patientNum, dayMax = 0, appInput, i = 0, valid = 0;

    printf("Patient Number: ");
    patientNum = inputIntPositive();
    index = findPatientIndexByPatientNum(patientNum, pa, maxPatients);

    if (index >= 0) 
    {
        printf("Year        : ");
        date.year = inputIntPositive();
        clearInputBuffer();

        printf("Month (1-12): ");
        date.month = inputIntRange(1, 12);

        printf("Day (1-");
        if (date.month == 4 || date.month == 9 || date.month == 11) 
        {
            dayMax = 30;
        }
        if (date.month == 2) 
        {
            if (date.year % 4 == 0) 
            {
                dayMax = 29;
            }
            else 
            {
                dayMax = 28;
            }
        }
        printf("%d)  : ", dayMax);
        date.day = inputIntRange(1, dayMax);

        while (valid == 0 && i < maxAppointments) {
            if ((app[i].patientNumber == patientNum) && (app[i].date.day == date.day) && (app[i].date.month == date.month) && (app[i].date.year == date.year)) 
            {
                valid = 1;
                appInput = i;
            }
            i++;
        }

        if (valid == 1 && app[appInput].patientNumber != 0) {
            printf("\n");
            displayPatientData(&pa[index], FMT_FORM);
            printf("Are you sure you want to remove this appointment (y,n): ");

            if (inputCharOption("yn") == 'y') 
            {
                app[appInput].patientNumber = 0;
                printf("\nAppointment record has been removed!\n\n");
            }
            else 
            {
                printf("Appointment removal canceled!\n\n");
            }
        }
        else 
        {
            printf("ERROR: No appointment found for this date!\n\n");
        }
    }
    else 
    {
        printf("ERROR: Patient record not found!\n\n");
        clearInputBuffer();
    }
}



//////////////////////////////////////
// UTILITY FUNCTIONS
//////////////////////////////////////

// Search and display patient record by patient number (form)
// (Copy your code from MS#2)

void searchPatientByPatientNumber(const struct Patient patient[], int max)
{
    int flag, input;
    printf("\nSearch by patient number: ");
    scanf("%d", &input);

    if (findPatientIndexByPatientNum(input, patient, max) != -1)
    {
        printf("\n");
        flag = findPatientIndexByPatientNum(input, patient, max);
        printf("Name  : %s\n", patient[flag].name);
        printf("Number: %05d\n", patient[flag].patientNumber);
        printf("Phone : ");
        displayFormattedPhone(patient[flag].phone.number);
        printf(" (%s)", patient[flag].phone.description);
        printf("\n\n");
    }
    else
    {
        printf("\n*** No records found ***\n\n");
    }
}

// Search and display patient records by phone number (tabular)
// (Copy your code from MS#2)

void searchPatientByPhoneNumber(const struct Patient patient[], int max)
{
    int i, flag = 0;
    char phone[PHONE_LEN + 1];
    clearInputBuffer();

    printf("\nSearch by phone number: ");
    fgets(phone, sizeof(phone), stdin);

    printf("\n");

    displayPatientTableHeader();

    for (i = 0; i < max + 1; i++)
    {
        if (strcmp(patient[i].phone.number, phone) == 0)
        {
            printf("%05d %-15s ", patient[i].patientNumber, patient[i].name);
            displayFormattedPhone(patient[i].phone.number);
            printf(" (%s)\n", patient[i].phone.description);
            flag++;
        }
    }
    printf("\n");

    if (flag == 0)
    {
        printf("*** No records found ***\n\n");
    }
}

// Get the next highest patient number
// (Copy your code from MS#2)

int nextPatientNumber(const struct Patient patient[], int max) {
    int nextNum, maxNum = patient[0].patientNumber, i;

    for (i = 0; i < max; i++) 
    {
        if (patient[i].patientNumber > maxNum) 
        {
            maxNum = patient[i].patientNumber;
        }
    }
    nextNum = maxNum + 1;
    return nextNum;
}

// Find the patient array index by patient number (returns -1 if not found)
// (Copy your code from MS#2)

int findPatientIndexByPatientNum(int patientNumber, const struct Patient patient[], int max)
{
    int i;
    for (i = 0; i < max; i++)
    {
        if (patientNumber == patient[i].patientNumber)
            return i;
    }
    return -1;
}

//////////////////////////////////////
// USER INPUT FUNCTIONS
//////////////////////////////////////

// Get user input for a new patient record
// (Copy your code from MS#2)

void inputPatient(struct Patient* patient) {
    printf("Patient Data Input\n");
    printf("------------------\n");
    printf("Number: %05d\n", patient->patientNumber);
    printf("Name  : ");
    inputCString(patient->name, 1, NAME_LEN);
    putchar('\n');
    inputPhoneData(&patient->phone);
}

// Get user input for phone contact information
// (Copy your code from MS#2)

void inputPhoneData(struct Phone* phone) {
    int choice;
    char inputNumber[PHONE_LEN + 1];
    printf("Phone Information\n");
    printf("-----------------\n");
    printf("How will the patient like to be contacted?\n");
    printf("1. Cell\n");
    printf("2. Home\n");
    printf("3. Work\n");
    printf("4. TBD\n");
    printf("Selection: ");
    choice = inputIntRange(1, 4);
    putchar('\n');

    switch (choice)
    {
    case 1:
        // Storing the description in the struct
        strncpy(phone->description, "CELL", PHONE_DESC_LEN);
        printf("Contact: %s\n", phone->description);
        printf("Number : ");
        inputCString(inputNumber, 10, 10);
        strcpy(phone->number, inputNumber);
        putchar('\n');

        break;

    case 2:
        // Storing the description in the struct
        strncpy(phone->description, "HOME", PHONE_DESC_LEN);
        printf("Contact: %s\n", phone->description);
        printf("Number : ");
        inputCString(inputNumber, 10, 10);
        strcpy(phone->number, inputNumber);
        putchar('\n');

        break;

    case 3:
        // Storing the description in the struct
        strncpy(phone->description, "WORK", PHONE_DESC_LEN);
        printf("Contact: %s\n", phone->description);
        printf("Number : ");
        inputCString(inputNumber, 10, 10);
        strcpy(phone->number, inputNumber);
        putchar('\n');

        break;

    case 4:
        // Storing the description in the struct
        strncpy(phone->description, "TBD", PHONE_DESC_LEN);
        *phone->number = '\0';
        break;
    }
}

//////////////////////////////////////
// FILE FUNCTIONS
//////////////////////////////////////

// Import patient data from file into a Patient array (returns # of records read)
/// ToDo:

int importPatients(const char* datafile, struct Patient patients[], int max) 
{

    int i = 0;

    FILE* file;
    file = fopen(datafile, "r");

    if (file != NULL) {
        i = 0;
        while (fscanf(file, "%d|%[^|]|%[^|]|%[^\n]", &patients[i].patientNumber, patients[i].name, patients[i].phone.description, patients[i].phone.number) != EOF)
        {
            i++;
            if (i >= max)
                break;
        }
        fclose(file);
    }
    else {
        printf("ERROR: File could not be read\n");
    }
    return i;
}

// Import appointment data from file into an Appointment array (returns # of records read)
// ToDo:

int importAppointments(const char* datafile, struct Appointment appoints[], int max) 
{
    int i, count = 0;
    FILE* fp = fopen(datafile, "r");

    if (fp != NULL) 
    {
        for (i = 0; i < max && !feof(fp); i++) 
        {
            if (fscanf(fp, "%d,%d,%d,%d,%d,%d",
                &appoints[i].patientNumber,
                &appoints[i].date.year,
                &appoints[i].date.month,
                &appoints[i].date.day,
                &appoints[i].time.hour,
                &appoints[i].time.min) == 6) 
            {
                count++;
            }
        }
    }
    else 
    {
        printf("ERROR\n");
    }
    fclose(fp);
    return count;
}

