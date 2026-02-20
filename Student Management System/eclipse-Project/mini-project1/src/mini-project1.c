#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

struct student {
	int id;
	char name[50];
	int age;
	float gpa;
};

struct node {
	struct student data;
	struct node *next;
};

struct node *head = NULL;

int idistaken(int id){
	struct node *temp = head;
	while(temp != NULL){
		if(temp->data.id == id){
			return 1;
		}
		temp = temp->next;
	}
	return 0;
}

void addStudent(const struct student *const ptr){
	if (idistaken(ptr->id)){
		printf("This ID is taken. Please try another ID.\n");
		return;
	}

	struct node *newnode = (struct node *)malloc(sizeof(struct node));
	newnode->data = *ptr;
	newnode->next = NULL;

	if(head == NULL){
		head = newnode;
	} else {
		struct node *temp = head;
		while(temp->next != NULL){
			temp = temp->next;
		}
		temp->next = newnode;
	}
	printf("Student added successfully.\n");
}

void displayStudents(void){
	struct node *temp = head;
	if(temp == NULL){
		printf("No students in the list.\n");
		return;
	}
	while(temp != NULL){
		printf("ID: %d\n", temp->data.id);
		printf("Name: %s\n", temp->data.name);
		printf("Age: %d\n", temp->data.age);
		printf("GPA: %f\n", temp->data.gpa);
		printf("....................\n");
		temp = temp->next;
	}
}

void searchStudentByID(int id){
	struct node *temp = head;
	while(temp != NULL){
		if(temp->data.id == id){
			printf("ID: %d\n", temp->data.id);
			printf("Name: %s\n", temp->data.name);
			printf("Age: %d\n", temp->data.age);
			printf("GPA: %f\n", temp->data.gpa);
			return;
		}
		temp = temp->next;
	}
	printf("Student not found.\n");
}

void updateStudent(int id){
	struct node *temp = head;
	while(temp != NULL){
		if(temp->data.id == id){
			printf("Existing details:\n");
			printf("ID: %d\n", temp->data.id);
			printf("Name: %s\n", temp->data.name);
			printf("Age: %d\n", temp->data.age);
			printf("GPA: %f\n", temp->data.gpa);

			int newID;
			printf("Enter the new student ID: \n");
			scanf("%d", &newID);

			if(newID != id && idistaken(newID)){
				printf("This ID is already taken. Update cancelled.\n");
				return;
			}
			temp->data.id = newID;

			printf("Enter the new student name: \n");
			scanf("%s", temp->data.name);
			printf("Enter the new student age: \n");
			scanf("%d", &temp->data.age);
			printf("Enter the new student GPA: \n");
			scanf("%f", &temp->data.gpa);
			printf("Student information has been updated.\n");
			return;
		}
		temp = temp->next;
	}
	printf("Student not found.\n");
}

void deleteStudent(int id){
	struct node *current = head;
	struct node *prev = NULL;

	while(current != NULL){
		if(current->data.id == id){
			printf("Deleting student:\n");
			printf("ID: %d\n", current->data.id);
			printf("Name: %s\n", current->data.name);
			printf("Age: %d\n", current->data.age);
			printf("GPA: %f\n", current->data.gpa);

			if(prev == NULL){
				head = current->next;
			} else {
				prev->next = current->next;
			}
			free(current);
			printf("Student with ID %d deleted successfully.\n", id);
			return;
		}
		prev = current;
		current = current->next;
	}
	printf("Student with ID %d not found.\n", id);
}

float calculateAverageGPA(void){
	struct node *temp = head;
	if(temp == NULL){
		printf("No students to calculate average GPA.\n");
		return 0;
	}
	float sum = 0;
	int count = 0;
	while(temp != NULL){
		sum += temp->data.gpa;
		count++;
		temp = temp->next;
	}
	return sum / count;
}

void searchHighestGPA(void){
	if(head == NULL){
		printf("No students in the list.\n");
		return;
	}
	struct node *highest = head;
	struct node *temp = head->next;
	while(temp != NULL){
		if(temp->data.gpa > highest->data.gpa){
			highest = temp;
		}
		temp = temp->next;
	}
	printf("Student with highest GPA:\n");
	printf("ID: %d\n", highest->data.id);
	printf("Name: %s\n", highest->data.name);
	printf("Age: %d\n", highest->data.age);
	printf("GPA: %f\n", highest->data.gpa);
}

int main(void){
	setvbuf(stdout, NULL, _IONBF, 0);
	setvbuf(stderr, NULL, _IONBF, 0);

	int case_num;
	float average;
	struct student tempStudent;

	while(1){
		printf("================================\n");
		printf("1. Add Student\n");
		printf("2. Display Students\n");
		printf("3. Search Student by ID\n");
		printf("4. Update Student by ID\n");
		printf("5. Delete Student by ID\n");
		printf("6. Calculate Average GPA\n");
		printf("7. Search for Student with Highest GPA\n");
		printf("8. Exit\n");
		printf("Please Enter the Operation Number: \n");
		scanf("%d", &case_num);
		printf("================================\n");

		switch (case_num){
		case 1:
			printf("Enter the student ID: \n");
			scanf("%d", &tempStudent.id);
			printf("Enter the student name: \n");
			scanf("%s", tempStudent.name);
			printf("Enter the student age: \n");
			scanf("%d", &tempStudent.age);
			printf("Enter the student GPA: \n");
			scanf("%f", &tempStudent.gpa);
			addStudent(&tempStudent);
			break;
		case 2:
			displayStudents();
			break;
		case 3:
			printf("Enter the ID: \n");
			scanf("%d", &tempStudent.id);
			searchStudentByID(tempStudent.id);
			break;
		case 4:
			printf("Enter the ID: \n");
			scanf("%d", &tempStudent.id);
			updateStudent(tempStudent.id);
			break;
		case 5:
			printf("Enter the ID: \n");
			scanf("%d", &tempStudent.id);
			deleteStudent(tempStudent.id);
			break;
		case 6:
			average = calculateAverageGPA();
			if(average > 0)
				printf("Average GPA is: %f\n", average);
			break;
		case 7:
			searchHighestGPA();
			break;
		case 8:
			return 0;
		default:
			printf("Wrong option, please enter a valid number.\n");
			break;
		}
	}
}
