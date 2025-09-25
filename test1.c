/*
Programmer: Parker Schemm 

Purpose: create a program that reads in a data file of a test that students took in class. 
The file contains thekey for the test and each students response to each question. For the first part, 
output the key to the test, each student, their grade, every answer for their question, every 
answer they got wrong, and the average test score of the class. Next, the program should output each question, 
the correct answer to that question, the percent of students that got it right, and the number of responses for 
each question option. Lastly, the program should sort each students grade in descending order from highest grade to 
lowest, show the median grade, show the frequency of student grades, and lastly show the most frequently occuring 
grade (mode). 

Assumption: Assume the text file has 29 questions. Assume each question is either A, B, C, D, E, blank, or *. 
Assume that there are no more than 100 students in the given text file. Assume that the format of the text file 
is consistent (characters are in correct place from line to line) in structure throughout the entire file. 
Assume that there are no other underlying errors inputting the text file.  

Algorithm: Accept String input and parse it into two primary 2D arrays that will be used throughout the entire 
program: key array and the answer array. These and many other variables will be used to store the results of each 
function which will then be sent to their respective output functions to display to the user.  

*/

#include<stdio.h>
#include<string.h>

//define global constants 
#define TOTAL_QUESTIONS 29
#define MAX_STUDENTS 100
const int MAX_CHOICES=5;

//all function prototypes 
void getKey(int key[TOTAL_QUESTIONS]);
int getInput(int answer[][TOTAL_QUESTIONS]);
char convertChar (int ans);
void outputKey(int key[TOTAL_QUESTIONS]);
void findGrade(int key[TOTAL_QUESTIONS], int answer[][TOTAL_QUESTIONS], int count, double grade[], int miss[][TOTAL_QUESTIONS]);
void printHeading(void); 
void outputResult(int key[TOTAL_QUESTIONS], int answer[]
[TOTAL_QUESTIONS], int count, double grade[], int miss[][TOTAL_QUESTIONS]); 
double findAvg(double grade[], int count);
void outputQuestionResult(int key[TOTAL_QUESTIONS], int answer[][TOTAL_QUESTIONS], int question_correct[], int question_response[][MAX_CHOICES+1], int count);
void printHeading2(void);
void correctQuestions(int miss[][TOTAL_QUESTIONS], int question_correct[], int count);
void numberOfResponses( int answer[][TOTAL_QUESTIONS], int question_response[][MAX_CHOICES+1], int count);
void sort(double grade[], int count);
void outputSort(double grade[], int count);
double findMedian(double grade[], int count);
void outputMedian(double median);
void findFrequency(double grade[], int frequency[], int count);
void printFrequency(int frequency[], int n, double grade[]);
double findMode(double grade[], int count);
void printMode(double mode);

int main(void) {
	
	int i; 
	char c; 
	int key[TOTAL_QUESTIONS]; //stores the answers to the students test 
	int answer[MAX_STUDENTS][TOTAL_QUESTIONS]; //store answers for all 29 students 
	int miss[MAX_STUDENTS][TOTAL_QUESTIONS]; //store question number that is incorrect for student 
	double grade[MAX_STUDENTS]; //stores the grade for each student 
	int question_correct[TOTAL_QUESTIONS]; //stores number of students that are correct for each question
	int question_response[TOTAL_QUESTIONS][MAX_CHOICES+1]; //stores number of students that have each response (Blank, A,B,C,D,E)
	int frequency[MAX_STUDENTS]; //stores frequency of unique grades
	int linesRead;
	double median; 
	double mode; 
	
	getKey(key);
	outputKey(key);	
	linesRead = getInput(answer);
	findGrade(key, answer, linesRead, grade, miss);
	printHeading();
	outputResult(key, answer, linesRead, grade, miss);  
	printHeading2();
	correctQuestions(miss, question_correct, linesRead);
	numberOfResponses(answer, question_response, linesRead);
	outputQuestionResult(key, answer, question_correct, question_response, linesRead);
	sort(grade, linesRead);
	outputSort(grade, linesRead);
	median = findMedian(grade, linesRead);
	outputMedian(median);
	findFrequency(grade, frequency, linesRead);
	printFrequency(frequency, linesRead, grade);
	mode = findMode(grade, linesRead);
	printMode(mode);

} 

/*
Get input from the users keyboard or from file. Only read in first line of string data.
Read in first 75 characters but do nothing with them.
Store the next 76 to 104 characters in key array.  
input: key (int [])
output: none 
*/
void getKey(int key[TOTAL_QUESTIONS]){

	char line[104]; 
	int i; 
	int j; 
	char c; 
	
	for(i=0; i < 75; i++)
		scanf("%c", &c); 

	for(j=0; j < TOTAL_QUESTIONS; j++){
		scanf("%c", &c);
		key[j]=c-'0';
	}


} //end getKey 


/*
Get input from the users keyboard or from file. Skip first line of string data.
Read in first 75 characters but do nothing with them.
Store the next 76 to 104 characters in 2D answer array. Return the number of lines read to main.  
input: answer (int [][])
output: none 
*/
int getInput (int answer [][TOTAL_QUESTIONS]){
	int i;
	int j; 
	int row=0; 
	char c;  
	
	while(scanf("%c", &c) != EOF){

		if(c== '\n'){


			for(i=0; i < 75; i++)
				scanf("%c", &c);

			j = 0;  // Reset j for each row

            while (j < TOTAL_QUESTIONS && scanf("%c", &c) != EOF) {
            	if (c != ' ' && c != '*') {
                    answer[row][j] = c - '0';  // Store as integer                    
            	}
				else{
					answer[row][j]= 0;	
				}
				j++;
					
			}
			
			row++; 
		}	 
		

	}
	return row-1; 

}

/*
Function to convert integer to char which implements a switch. 
Input: ans (int)
output: none
*/
char convertChar (int ans) {
   switch (ans) {
      case 1:
	 return 'A';
	 break;
      case 2:
	 return 'B';
	 break;
      case 3:
	 return 'C';
	 break;
      case 4:
	 return 'D';
	 break;
      case 5:
	 return 'E';
	 break;
      default:
	 return ' ';
   }
}

/*
Function to print out the key at the very beginning of the output 
input: key (int [TOTAL_QUESTIONS])
output: each element of the key converted to char
*/
void outputKey(int key[TOTAL_QUESTIONS]) {
	int i;
	char c;  
	
	printf("\nKey:		");
	
	for(i=0; i < TOTAL_QUESTIONS; i++) {
		c = convertChar(key[i]);
		printf("%c", c);
	}

} //end outputKey 

/* 
Compare answers with the key, stores the incorrect question numbers in miss[][TOTAL_QUESTIONS] and 
find the grade[i] for the student. Use two loops with the outer looping through the total lines read and the 
inner looping through each question and compare the answer with the key, keep track of the number of correct for 
that student, and calculate that students grade. 
input: key(int []), answer (int [][]), count (int), grade (double []), miss(int [][])
output: none 
*/
void findGrade(int key[TOTAL_QUESTIONS], int answer[][TOTAL_QUESTIONS], int count, double grade[], int miss[][TOTAL_QUESTIONS]){

	int i; 
	int j; 
	double correct=0; 

	double avg=0; 

	printf("\n");

	for (i=0;i<count;i++) {


		for (j=0;j< TOTAL_QUESTIONS;j++){

			if(answer[i][j]==key[j]){
				correct++; 
			}

			//if the key doesn't match a students answer store the incorrect question number and their answer in 
			//the miss 2d array 
			else{
				miss[i][j]=key[j];
			}

		}
		
		grade[i]= 100 * (correct/ (double) TOTAL_QUESTIONS);
	
		correct=0; //reset correct variable to zero 
	}

}

/*
Function to find the average grade of the entire class. Loop through grades array and add each element 
to the total variable then proceed with average calculation and return that number. 
Input: grade (double []), count (int)
Output: none 
*/
double findAvg(double grade[], int count){
	double totalCor=0; 
	int i;
	double avg; 

	for(i=0; i<count; i++){

		totalCor += grade[i];
	}

	avg = totalCor / (double) count;
	return avg; 
}

/*
Simple function to print the first heading. 
Input: none
Output: Heading for first block of data 
*/
void printHeading(void) {

	printf("\nStudent	Grade	Answer                       Wrong Questions\n"); 

}

/*
Function to output the first batch of results containing each student, their grade, their answers, and their 
incorrect question numbers. Use 1 outer for loop and 2 seperate nested for loops. The first nested for loop 
will print out the converted letter answer choices, while the second nested loop will print out the index of their missed 
questions. Lastly calls the average function and outputs the average of the entire class.  
Input:  key(int []), answer (int [][]), count (int), grade (double []), miss(int [][])
Output: i + 1 (int), grade (double []), answer (int [][]), and their incorrect question numbers or k+1(int) 
*/
void outputResult(int key[TOTAL_QUESTIONS], int answer[]
[TOTAL_QUESTIONS], int count, double grade[], int miss[][TOTAL_QUESTIONS]) {
	
	int i; 
	int j; 
	int k; 
	double avg; 
	char c; 

	for(i=0; i < count; i++){

		printf("\n");
		printf("%i      %.2lf ", i + 1, grade[i]);

		for(j=0; j < TOTAL_QUESTIONS; j++) {
			
			//print out the letter answer choices for each student 
			c= convertChar(answer[i][j]);
			printf("%c", c);                   

			//print out the missed questions 

		}
		printf(" ");
		for(k=0; k< TOTAL_QUESTIONS; k++){
			//if miss element isn't equal to zero, then they got it wrong
			if(miss[i][k]!=0){
				printf("%i ", k+1);
			}
			else
				printf(" ");
			

		}

	printf("\n"); 

	}
	
	avg = findAvg(grade, count);
	printf("\nThe class average is %.2lf\n", avg);

}//end outputResults

/*
Function to find how many students got a particular question right. Loop through the total questions and within that loop 
through each student and use the miss array to determine how many students got the question right. 
Input: miss (int [][]), question_correct (int []), count (int)
Output: none 
*/
void correctQuestions(int miss[][TOTAL_QUESTIONS], int question_correct[], int count){

	int i; 
	int j; 
	int right = 0; 

	//loop through the questions 
	for(i=0; i < TOTAL_QUESTIONS; i++){
		
		right = 0; 
		//loop through each students answer to that question 
		for(j=0; j<count; j++){

			//if miss element is equal to zero then student got it right 
			if(miss[j][i]==0){
				right++; 
			}
		
		}
		question_correct[i]=right;
		
	}

}

 
/*
 * function to save number of responses either blank, a,b,c,d, e to 2d array
 * loop through the questions then within that loop through each students response and count 
 * each response for each question then save that to correct index of question_response array 
 * Input: answer (int [][]), question_response (int [][]), count (int)
 * Output: none 
 *  */
void numberOfResponses( int answer[][TOTAL_QUESTIONS], int question_response[][MAX_CHOICES+1], int count){

	int i; 
	int j; 
	int blankCount = 0; 
	int aCount = 0; 
	int bCount = 0; 
	int cCount = 0; 
	int dCount = 0; 
	int eCount = 0; 


	//loop through the questions 
	for(i=0; i < TOTAL_QUESTIONS; i++){
		
		
		//loop through each students answer to that question 
		for(j=0; j<count; j++){

			
			if(answer[j][i]==0){
				blankCount++;
			}
			else if(answer[j][i]==1){
				aCount++;
			}
			else if(answer[j][i]==2){
				bCount++;
			}
			else if(answer[j][i]==3){
				cCount++; 
			}
			else if(answer[j][i]==4){
				dCount++; 
			}
			else{
				eCount++; 
			}
		}

		//set the total count of each answer to the proper location in question response
		question_response[i][0]=blankCount; 
		question_response[i][1]=aCount; 
		question_response[i][2]=bCount; 
		question_response[i][3]=cCount; 
		question_response[i][4]=dCount; 
		question_response[i][5]=eCount;  
	
		//reset each counter 
		blankCount = 0; 
		aCount = 0; 
		bCount = 0; 
		cCount = 0; 
		dCount = 0; 
		eCount = 0;
	}


}//end numberOfReponses

/*
Function to show the output for the second block of data containing the questions, the percent correct, 
and the number of responses for each question. Use an outer for loop to go through the questions then use 
an inner loop to go through the question_response array
Input:  key(int []), answer (int [][]), question_correct(int []), question_response(int [][]), count (int)
Output: the question number or i + 1 (int), key (int []), percentCor (double), question_response(int [][])  
*/
void outputQuestionResult(int key[TOTAL_QUESTIONS], int answer[][TOTAL_QUESTIONS], int question_correct[], int question_response[][MAX_CHOICES+1], int count) {

	int i; 
	int j; 
	char c; 
	double percentCor; 
	char q;

	for(i=0; i<TOTAL_QUESTIONS; i++){
		c = convertChar(key[i]);
		percentCor = 100*((double) question_correct[i] / (double) count);

		printf("%i                %c         %.2lf                 ", i+1, c, percentCor);

		for(j=0; j<MAX_CHOICES+1; j++){
	
			printf("%i      ", question_response[i][j]);
			
		}
		printf("\n");

	}

}

/*
Simple function to print the second heading for the second block of information 
about each question. 
Input: none 
Output: heading for second block of statistical information 
*/
void printHeading2(void) {

	printf("\nQuestion	Key	   Correct %%     	Number of Responses\n");
	printf("                          Students               Blank	A	B	C	D	E\n");

}

/*
This function uses a bubble sort algorithm to sort each students grade in descending order, 
from highest grade to lowest grade. Use two loops with second inner loop comparing the two 
consecutive elements in the grade array and switching their values if the first is less than the second. 
Input: grade (double []), count (int)
Output: none 
*/
void sort(double grade[], int count){

	int i; 
	int j;
	double temp; 


	for(i=0; i<count - 1; i++){

		  
    	// loop to compare array elements
		for(j=0; j< count -i - 1; j++) {

			// compare two adjacent elements and switch their values 
			if(grade[j] < grade[j + 1]) {

				temp = grade[j]; 
				grade[j] = grade[j + 1];
				grade[j+1] = temp; 

			}
		}
	}

}

/*
This function outputs the contents of the already sorted grade array. 
Simply loop through entire array and print each element. 
Input: grade (double []), count (int)
Output: grade (double [])
*/
void outputSort(double grade[], int count){

	int i; 

	printf("\nAfter sort: \n");
	printf("Grade\n");

	for(i=0; i < count; i++){

		printf("%.2lf \n", grade[i]);
	}

	printf("\n");
}

/*
Function to find the median/middle of grade array. If the remainder 
of the size of the array is 2, then the size is even so the average 
of the two middle elements must be taken to return the median. 
Input: grade (double []), count (int)
Output: none
*/
double findMedian(double grade[], int count){

	if(count%2==1)
		return grade[(count+1)/2-1];
	else
		return (grade[count/2-1]+grade[count/2])/2;

}

/*
Function to output the median variable which was already calculated. 
Input: median (double)
Output: median (double)
*/
void outputMedian(double median){

	printf("The median is %.2lf\n", median);
}


/*
Function to find unique grade and its frequency from grade. First initialize frequency array to zero for each 
element. Since grade array has already been sorted, two of the same values would be in consecutive spaces. 
Check for this and increment the frequency array element. 
Input: grade (double []), frequency (int []), count (int)
Output: none 
*/
void findFrequency(double grade[], int frequency[], int count){

	int i; 
	int j; 
	int k; 
 

	
	 // Initialize frequency array to 0
	for (k= 0; k < count; k++) {
        frequency[k] = 0;
    }
	
	for(i=0; i< count; i++){

		for(j=0; j<count; j++){

			if(grade[i]==grade[j])
				frequency[i]++; 
		} 


	}

}

/*
Function to print the frequency of each grade. 
Print out the frequency index only for unique grades.
Input: frequency (int []), n (int), grade (double [])
Output: grade( double []), frequency (int []) 
*/
void printFrequency(int frequency[], int n, double grade[]){

	int i;
	int uniqueCount; 

	printf("Grade       Frequency\n");
	
	for(i=0;i<n;i++) {

		if( i == n - 1 || grade[i]!=grade[i+1])
			printf("%.2lf       %i\n", grade[i], frequency[i]);
			

	}

}

/*
Function to find and return the most commonly occuring grade. 
Use a counter, maxValue, and maxCount to compare the same elements to find
which is the most common. 
Input: grade (double []), count (int)
Output: none 
*/
double findMode(double grade[], int count){
	double maxValue = 0;
	int maxCount = 0; 
	int i; 
	int j; 
	int c; 


	for(i=0; i< count; i++){
		c = 0; 

		for(j=0; j< count; j++){

			if(grade[i]==grade[j]){
				c++; 
			}
		}

		if (c > maxCount) {
			maxCount = c; 
			maxValue = grade[i];

		}

	}

	return maxValue; 

}

/*
Function to print the mode variable 
Input: mode (double)
Output: mode (double)
*/
void printMode(double mode){

	printf("The mode is %.2lf\n", mode);
}

//Programmer: Parker Schemm
