
//author - Maryrose Escourse,Lakhwindar Madhar,Edwin Liu and Abhishek Bhatt
#define _CRT_SECURE_NO_WARNINGS   // Allows usage of scanf without warnings
#define MAX 10                    // Maximum number of employees allowed
#include <stdio.h>                // Includes standard I/O functions
#include "Employee.h"             // Includes the Employee struct

// ------------------------ FUNCTION PROTOTYPES ------------------------
//by-Lakhwindar Madhar
void addEmployee(struct Employee employees[], int* employeeCnt);     // Adds a new employee to the array
void deleteEmployee(struct Employee employees[], int* employeeCnt);   // Deletes an employee by ID
void displayEmployees(struct Employee employees[], int cnt);          // Displays employees with filters
void searchEmployee(struct Employee employees[], int cnt);            // Searches for an employee by ID  
void calculateAverage(int cnt, struct Employee employees[]);          // Calculates average salaries   
void displayComparison(int cnt, struct Employee employees[]);         // Displays salary comparisons 
int stringEqual(char s1[], char s2[]);                                // Compares two strings for equality

// ----------------------------- MAIN FUNCTION -----------------------------
//by-Maryrose Escourse
int main(void) {
	//VARIABLES
	struct Employee employees[MAX];          // Array to store up to MAX employee records
	int choice;                              //menu choice
	int cnt = 0;                             //count of employees
	int* employeeCnt = &cnt;                 //pointer for count of employees

	do {                           // Loop to repeatedly show menu until user exits
		//menu
		printf("Pay Scale Comparison for Equity and Inclusion\n"); //heading
		printf("1. Add employee\n");                               //option 1 for add employee
		printf("2. Delete employee\n");                            //option 2 for deleting
		printf("3. Display employees\n");                          //option 3 to displays employees with filters
		printf("4. Search employee\n");                            //option 4 to searches for an employee by ID
		printf("5. Calculate average salaries\n");                 //option 5 to calculates average salaries
		printf("6. Display comparison\n");                         //option 6 to displays salary comparisons 
		printf("0. Exit\n");                                       // option 0 to exit

		//validate input
		do {
			printf("\nEnter choice: ");    //prompt choice
			scanf("%d", &choice);          //read user input

			if (choice > 6 || choice < 0) { //if choice is invalid
				printf("Error. Enter number from given options (0-6)\n");
			}
		} while (choice > 6 || choice < 0);

		switch (choice) {                          // Handles different actions
		case 0:                                    // Exit case 
			printf("Exiting Program...");
			break;
		case 1:                                    // Add employee
			addEmployee(employees, employeeCnt);
			break;
		case 2:                                    // Delete employee
			deleteEmployee(employees, employeeCnt);
			break;
		case 3:                                    // Display employees
			displayEmployees(employees, cnt);
			break;
		case 4:                                    // Search employee
			searchEmployee(employees, cnt);
			break;
		case 5:                                    // Calculate averages
			calculateAverage(cnt, employees);
			break;
		case 6:                                    // Display comparisons
			displayComparison(cnt, employees);
			break;
		}

	} while (choice != 0);

	return 0;
}
// ----------------------------- ADD EMPLOYEE -----------------------------
//by-Lakhwindar Madhar
void addEmployee(struct Employee employees[], int* employeeCnt) {
	int isValid = 0; // flag for gender input
	int matchID = 0; // flag for if ID already exists

	if (*employeeCnt >= MAX) {   //check if array is full
		printf("You have reached the maximum number of employees.\n");
	}
	else {

		//Input Employee ID
		do {
			matchID = 0;                      // Reset duplicate flag
			printf("Enter employee ID: ");
			scanf("%d", &employees[*employeeCnt].ID);  // Store ID
			while (getchar() != '\n');

			if (employees[*employeeCnt].ID < 0) {         // ID cannot be negative
				printf("Error. ID cannot be a negative number.\n");
			}

			for (int i = 0; i < *employeeCnt; i++) {       // Check for duplicate ID
				if (employees[*employeeCnt].ID == employees[i].ID) {
					printf("Error. ID already exists. Enter a different ID.\n");
					matchID = 1;  // Duplicate found
				}
			}

		} while (employees[*employeeCnt].ID < 0 || matchID);// Repeat if invalid

		//Input Name
		printf("Enter employee name: ");
		scanf(" %29[^\n]", employees[*employeeCnt].name);
		while (getchar() != '\n');

		//Input Gender
		do {
			printf("Enter employee gender(Male,Female,Non-binary): ");
			scanf(" %19[^\n]", employees[*employeeCnt].gender);
			while (getchar() != '\n');

			if (stringEqual(employees[*employeeCnt].gender, "male") ||
				stringEqual(employees[*employeeCnt].gender, "Male") ||
				stringEqual(employees[*employeeCnt].gender, "female") ||
				stringEqual(employees[*employeeCnt].gender, "Female") ||
				stringEqual(employees[*employeeCnt].gender, "non-binary") ||
				stringEqual(employees[*employeeCnt].gender, "Non-binary")) {
				isValid = 1; // Valid gender
			}
			else {
				isValid = 0;   // Invalid input
				printf("Error. Please enter 'male', 'female', or 'non-binary'.\n");
			}

		} while (!isValid);   // Repeat if invalid

		//Input Ethnicity
		printf("Enter employee ethnicity: ");
		scanf(" %19[^\n]", employees[*employeeCnt].ethnicity); // Get ethnicity
		while (getchar() != '\n');

		//// Salary validation
		do {
			printf("Enter employee salary: "); // Salary cannot be negative
			scanf("%f", &employees[*employeeCnt].salary);// Read salary
			while (getchar() != '\n');

			if (employees[*employeeCnt].salary < 0) {   // Check for invalid (negative) salary
				printf("Error. Salary cannot be a negative number.\n");
			}
		} while (employees[*employeeCnt].salary < 0);// Repeat until valid salary entered

		printf("\nEmployee added successfully!\n\n");
		(*employeeCnt)++;// Increase number of employees stored
	}
}

// ----------------------------- DELETE EMPLOYEE -----------------------------
// by-Edwin Liu 
void deleteEmployee(struct Employee employees[], int* employeeCnt) {
	int id; //placeholder user input id
	int matchID = 0; // flag for finding ID
	int index; //saves the index of found id
	char confirm = 'N'; //confirmation for deletion

	if (*employeeCnt == 0) {// If no employees exist
		printf("Error. There are no employees in the database.\n");
		printf("Create one first.\n\n");
	}
	else {
		//Prompt user for ID
		do {
			printf("Enter employee ID: ");// Prompt for ID
			scanf("%d", &id);               // Read ID
			while (getchar() != '\n');

			if (id < 0) {                 // Invalid ID check
				printf("Error. ID cannot be a negative number.\n");
			}
		} while (id < 0);        // Repeat until valid

		//Search for ID
		for (int i = 0; i < *employeeCnt; i++) {
			if (id == employees[i].ID) {// ID match found
				printf("ID found!\n");
				matchID = 1; // Mark ID as found
				index = i;// Save index of employee
			}
		}

		if (matchID) {// If found, display employee details
			//Print employee info
			printf("\nEmployee Details\n");
			printf("================\n");
			printf("ID: %d\n", employees[index].ID);
			printf("Name: %s\n", employees[index].name);
			printf("Gender: %s\n", employees[index].gender);
			printf("Ethnicity: %s\n", employees[index].ethnicity);
			printf("Salary: %.2f\n", employees[index].salary);

			//Confirm deletion
			do {
				printf("ARE YOU SURE YOU WANT TO DELETE? (Y/N)\n");
				scanf(" %c", &confirm);// Read confirmation
				while (getchar() != '\n');
				// Must be Y, y, N, or n. Otherwise, ask again.
				if (confirm != 'Y' && confirm != 'y' && confirm != 'N' && confirm != 'n') {
					printf("Error. Please enter Y or N.\n");
				}
			} while (confirm != 'Y' && confirm != 'y' && confirm != 'N' && confirm != 'n');

			//delete if yes
			if (confirm == 'Y' || confirm == 'y') {
				for (int i = index; i < *employeeCnt - 1; i++) {
					employees[i] = employees[i + 1];
				}

				(*employeeCnt)--; //decrease count

				printf("Employee deleted successfully.\n\n");
			}
			else {  // User cancelled deletion
				printf("Deletion cancelled.\n\n");
			}
		}
		else {// ID was not found
			printf("ID not found!\n\n");
		}
	}
}
// ----------------------------- DISPLAY EMPLOYEES -----------------------------
//by-Edwin Liu
void displayEmployees(struct Employee employees[], int cnt) {
	int choice = 0;     //choice for what category do display
	char gender[20];    //placeholder for user input
	char ethnicity[20]; //placeholder for user input
	int match = 0;      //flag for search
	int isValid = 0;    // flag for gender input
	int index[MAX];     //store index for which employees to display
	int countMatch;     //counts the amount of matches when searching

	if (cnt == 0) {   // If no employees exist, display error
		printf("Error. There are no employees in the database.\n");
		printf("Create one first.\n\n");
	}
	else {// Display filter menu
		printf("Display Employees\n");
		printf("1. Filter by gender\n");
		printf("2. Filter by ethnicity\n");
		printf("3. Filter by gender and ethnicity\n");
		printf("4. Show all employees\n");
		// Validate menu choice
		do {
			printf("\nEnter choice: ");
			scanf("%d", &choice);

			if (choice < 1 || choice > 4) {
				printf("Error. Enter number from given options (0-6)\n");
			}
		} while (choice < 1 || choice > 4);
	}

	switch (choice) {
		// ------------------ CASE 1: FILTER BY GENDER ------------------
	case 1:
		// Ask user for gender and validate it
		do {
			printf("Enter gender: ");
			scanf(" %19[^\n]", &gender);
			while (getchar() != '\n');

			//validate input
			if (stringEqual(gender, "male") ||
				stringEqual(gender, "Male") ||
				stringEqual(gender, "female") ||
				stringEqual(gender, "Female") ||
				stringEqual(gender, "non-binary") ||
				stringEqual(gender, "Non-binary")) {
				isValid = 1;// valid input
			}
			else {
				isValid = 0;// invalid -> ask again
				printf("Error. Please enter 'male', 'female', or 'non-binary'.\n");
			}
		} while (!isValid);

		// Search for employees with matching gender
		countMatch = 0; //counts amount of employees of wanted gender
		match = 0;
		for (int i = 0; i < cnt; i++) {
			if (stringEqual(gender, employees[i].gender)) {
				match = 1;// found at least on
				index[countMatch] = i;// store index
				countMatch++;// increase match count
			}
		}
		// If matches found, print them
		if (match) {
			printf("\nEmployees Matching Gender: %s\n", gender);
			printf("=======================================\n");

			for (int i = 0; i < countMatch; i++) {
				printf("ID: %d\n", employees[index[i]].ID);
				printf("Name: %s\n", employees[index[i]].name);
				printf("Gender: %s\n", employees[index[i]].gender);
				printf("Ethnicity: %s\n", employees[index[i]].ethnicity);
				printf("Salary: %.2f\n", employees[index[i]].salary);
				printf("-----------------------------------\n");
			}
		}
		else {
			printf("No employees found identify as %s\n\n", gender);
		}
		break;
		// ------------------ CASE 2: FILTER BY ETHNICITY ------------------
	case 2:
		printf("Enter ethnicity: ");
		scanf(" %19[^\n]", &ethnicity);
		while (getchar() != '\n');

		//search
		countMatch = 0; //counts amount of employees of wanted ethnicity
		match = 0;
		for (int i = 0; i < cnt; i++) {
			if (stringEqual(ethnicity, employees[i].ethnicity)) {
				match = 1;
				index[countMatch] = i;
				countMatch++;
			}
		}

		// Display results
		if (match) {
			printf("\nEmployees Matching Ethnicity: %s\n", ethnicity);
			printf("=======================================\n");

			for (int i = 0; i < countMatch; i++) {
				printf("ID: %d\n", employees[index[i]].ID);
				printf("Name: %s\n", employees[index[i]].name);
				printf("Gender: %s\n", employees[index[i]].gender);
				printf("Ethnicity: %s\n", employees[index[i]].ethnicity);
				printf("Salary: %.2f\n", employees[index[i]].salary);
				printf("-----------------------------------\n");
			}
		}
		else {
			printf("No employees found identify as %s and %s\n\n", ethnicity);
		}
		break;
		// ------------------ CASE 3: FILTER BY GENDER AND ETHNICITY ------------------
	case 3:
		do {// Validate gender again like case 1
			printf("Enter gender: ");
			scanf(" %19[^\n]", &gender);
			while (getchar() != '\n');

			//validate input
			if (stringEqual(gender, "male") ||
				stringEqual(gender, "Male") ||
				stringEqual(gender, "female") ||
				stringEqual(gender, "Female") ||
				stringEqual(gender, "non-binary") ||
				stringEqual(gender, "Non-binary")) {
				isValid = 1;
			}
			else {
				isValid = 0;
				printf("Error. Please enter 'male', 'female', or 'non-binary'.\n");
			}
		} while (!isValid);
		// Get ethnicity input
		printf("Enter ethnicity: ");
		scanf(" %19[^\n]", &ethnicity);
		while (getchar() != '\n');

		//Search for BOTH gender and ethnicity match
		countMatch = 0; //counts amount of employees of wanted gender and ethnicity
		match = 0;
		for (int i = 0; i < cnt; i++) {
			if (stringEqual(gender, employees[i].gender) && stringEqual(ethnicity, employees[i].ethnicity)) {
				match = 1;// found match
				index[countMatch] = i;// store index
				countMatch++;// increase match count
			}
		}
		// Display results
		if (match) {
			printf("\nEmployees Matching Gender: %s and Ethnicity: %s\n", gender, ethnicity);
			printf("=======================================\n");

			for (int i = 0; i < countMatch; i++) {
				printf("ID: %d\n", employees[index[i]].ID);
				printf("Name: %s\n", employees[index[i]].name);
				printf("Gender: %s\n", employees[index[i]].gender);
				printf("Ethnicity: %s\n", employees[index[i]].ethnicity);
				printf("Salary: %.2f\n", employees[index[i]].salary);
				printf("-----------------------------------\n");
			}
		}
		else {
			printf("No employees found identify as %s and %s\n\n", gender, ethnicity);
		}
		break;
		// ------------------ CASE 4: SHOW ALL EMPLOYEES ------------------
	case 4:
		printf("Employees\n");
		printf("=========\n");

		for (int i = 0; i < cnt; i++) {
			printf("ID: %d\n", employees[i].ID);
			printf("Name: %s\n", employees[i].name);
			printf("Gender: %s\n", employees[i].gender);
			printf("Ethnicity: %s\n", employees[i].ethnicity);
			printf("Salary: %.2f\n", employees[i].salary);
			printf("-----------------------------------\n");
		}
		break;
	}
}
// ----------------------------- SEARCH EMPLOYEE -----------------------------
//by-Maryrose Escourse
void searchEmployee(struct Employee employees[], int cnt) {
	int id; //placeholder user input id
	int matchID = 0; // flag for finding ID
	int index; //saves the index of found id
	// If no employees exist in the array
	if (cnt == 0) {
		printf("Error. There are no employees in the database.\n");
		printf("Create one first.\n\n");
	}
	else {
		// Ask user repeatedly for a valid (non-negative) ID
		do {
			printf("Enter employee ID: ");
			scanf("%d", &id);
			while (getchar() != '\n');

			if (id < 0) {
				printf("Error. ID cannot be a negative number.\n");
			}
		} while (id < 0);

		// Loop through all employees to search for matching ID
		for (int i = 0; i < cnt; i++) {
			// If ID matches the current employee's ID
			if (id == employees[i].ID) {
				printf("ID found!\n");
				matchID = 1;    // set flag to indicate the ID exists
				index = i;      // store index where match occurred
			}
		}
		// If match was found, display the employee information
		if (matchID) {
			printf("Employee Details\n");
			printf("================\n");
			printf("ID: %d\n", employees[index].ID);
			printf("Name: %s\n", employees[index].name);
			printf("Gender: %s\n", employees[index].gender);
			printf("Ethnicity: %s\n", employees[index].ethnicity);
			printf("Salary: %.2f\n\n", employees[index].salary);
		}
		else {// No match found in the entire array
			printf("ID not found!\n\n");
		}
	}
}
// ----------------------------- CALCULATE AVERAGES -----------------------------
void calculateAverage(int cnt, struct Employee employees[]) {
	//by Abhishek Bhatt
	int process = 1; //flag 
	// If no employees exist, stop function
	if (cnt == 0) {
		printf("Error. There are no employees in the database.\n\n");
		process = 0;
	}
	// Variables to store total salary for each gender
	float maleSum = 0, femaleSum = 0, nonBinarySum = 0;
	// Counters for each gender category
	int maleCnt = 0, femaleCnt = 0, nonBinaryCnt = 0;
	//important variable for ethnicity average
	char uniqueEthnicity[MAX][20];
	float ethSum[MAX] = { 0 };
	int ethCnt[MAX] = { 0 };
	int uniqueEthTotal = 0;
	if (process == 1) {
		// Loop through all employees
		for (int i = 0; i < cnt; i++) {
			// GENDER AVERAGES
			if (stringEqual(employees[i].gender, "male") || stringEqual(employees[i].gender, "Male")) {// Check if gender of this employee is male
				maleSum += employees[i].salary;// add salary to male total
				maleCnt++;// increase male count
			}
			// Check if gender is female
			else if (stringEqual(employees[i].gender, "female") || stringEqual(employees[i].gender, "Female")) {
				femaleSum += employees[i].salary; // add salary to female total
				femaleCnt++;                      // increase female count
			}
			else {// If not male or female, treat as non-binary
				nonBinarySum += employees[i].salary;// add salary to non-binary total
				nonBinaryCnt++; // increase non-binary count
			}

			// ETHNICITY check
			int found = 0;// flag: 1 if ethnicity already exists, 0 if new
			int ethIndex = 0;// index where this employee's ethnicity data is stored
			// Search if this ethnicity already exists in the list
			for (int j = 0; j < uniqueEthTotal; j++) {
				if (stringEqual(uniqueEthnicity[j], employees[i].ethnicity)) {
					found = 1;// ethnicity found
					ethIndex = j;   // store matching ethnicity index
				}
			}
			// If ethnicity was not found
			if (!found) {
				strcpy(uniqueEthnicity[uniqueEthTotal], employees[i].ethnicity);
				ethIndex = uniqueEthTotal;   // new ethnicity entry position
				uniqueEthTotal++; // increase total count of unique ethnicities
			}
			// Add employee's salary to the correct ethnicity total
			ethSum[ethIndex] += employees[i].salary;
			ethCnt[ethIndex]++;// Increase employee count for that ethnicity

		}
		// ---------------- PRINT RESULTS ----------------
		printf("\n--- Average Salary by Gender ---\n");
		if (maleCnt > 0) printf("Male: %.2f\n", maleSum / maleCnt);
		if (femaleCnt > 0) printf("Female: %.2f\n", femaleSum / femaleCnt);
		if (nonBinaryCnt > 0) printf("Non-Binary: %.2f\n", nonBinarySum / nonBinaryCnt);

		printf("\n--- Average Salary by Ethnicity ---\n");

		// Print average salary for each unique ethnicity
		for (int i = 0; i < uniqueEthTotal; i++) {
			printf("%s: %.2f\n", uniqueEthnicity[i], ethSum[i] / ethCnt[i]);
		}

		printf("\n");
	}
}
// ----------------------------- DISPLAY COMPARISON -----------------------------
//by - Abhishek Bhatt
void displayComparison(int cnt, struct Employee employees[]) {
	int process = 1; //flag
	// If there are zero employees, no comparison can be done
	if (cnt == 0) {
		printf("Error. There are no employees in the database.\n\n");
		process = 0;
	}
	// Variables to store the sum of salaries based on gender
	float maleSum = 0, femaleSum = 0, nonBinarySum = 0;
	// Variables to count how many employees exist in each gender category
	int maleCnt = 0, femaleCnt = 0, nonBinaryCnt = 0;
	//variavles for ethnicity comparision
	char uniqueEthnicity[MAX][20];
	float ethSum[MAX] = { 0 };
	int ethCnt[MAX] = { 0 };
	int uniqueEthTotal = 0;
	if (process == 1) {
		// Loop through each employee in the array
		for (int i = 0; i < cnt; i++) {
			// Check if employee identifies as male
			if (stringEqual(employees[i].gender, "male") || stringEqual(employees[i].gender, "Male")) {
				maleSum += employees[i].salary;// add salary to male total
				maleCnt++;// increment male count
			}

			// Check if employee identifies as female
			else if (stringEqual(employees[i].gender, "female") || stringEqual(employees[i].gender, "Female")) {
				femaleSum += employees[i].salary;// add salary to female total
				femaleCnt++;// increment female count
			}

			// All other gender identities treated as non-binary
			else {
				nonBinarySum += employees[i].salary;// add salary to NB total
				nonBinaryCnt++;// increment NB count
			}
			//ETHNICITY PAY CALCULATION
			int found = 0;// flag to check whether ethnicity already exists
			int ethindex = 0;// the position in arrays where this ethnicity’s totals are stored
			// Loop through all unique ethnicities found so far
			for (int j = 0; j < uniqueEthTotal; j++) {
				// Check if current employee's ethnicity matches an existing one
				if (stringEqual(uniqueEthnicity[j], employees[i].ethnicity)) {
					found = 1;// ethnicity already stored
					ethindex = j;// set index to the matching ethnicity slot
				}
			}
			// If ethnicity was not found, add it as a new unique ethnicity
			if (!found) {
				strcpy(uniqueEthnicity[uniqueEthTotal], employees[i].ethnicity);
				ethindex = uniqueEthTotal;// index for this newly added ethnicity
				uniqueEthTotal++;// increase count of unique ethnicities
			}
			// Add salary to correct ethnicity group
			ethSum[ethindex] += employees[i].salary;
			ethCnt[ethindex]++;// Increment number of employees for this ethnicity
		}
		// ---------------------- DISPLAY PAY COMPARISONS ----------------------
		printf("\n--- Pay Comparison ---\n");

		// Gender Comparisons
		// Compare male vs female if both groups exist
		if (maleCnt > 0 && femaleCnt > 0)
			printf("Male - Female Gap: %.2f\n", (maleSum / maleCnt) - (femaleSum / femaleCnt));
		// Compare male vs non-binary
		if (maleCnt > 0 && nonBinaryCnt > 0)
			printf("Male - Non-Binary Gap: %.2f\n", (maleSum / maleCnt) - (nonBinarySum / nonBinaryCnt));
		// Compare female vs non-binary
		if (femaleCnt > 0 && nonBinaryCnt > 0)
			printf("Female - Non-Binary Gap: %.2f\n", (femaleSum / femaleCnt) - (nonBinarySum / nonBinaryCnt));

		// Ethnicity Comparison
		for (int i = 0; i < uniqueEthTotal; i++) {
			for (int j = i + 1; j < uniqueEthTotal; j++) {
				float gap =
					(ethSum[i] / ethCnt[i]) -
					(ethSum[j] / ethCnt[j]);

				printf("%s - %s Gap: %.2f\n",
					uniqueEthnicity[i], uniqueEthnicity[j], gap);
			}
		}
	}
}

//-----------------------find if strings are equal-----------------------
//by -Maryrose Escourse
int stringEqual(char s1[], char s2[]) {
	int loop = 1;
	int equal = 1;
	int i = 0;
	//loop to find if not equal
	while (loop == 1 && s1[i] != '\0' && s2[i] != '\0') {
		if (s1[i] != s2[i]) {
			loop = 0;
			equal = 0;
		}
		i++;
	}

	return equal;
}
