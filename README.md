# c_test_grader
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
