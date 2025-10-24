//Assignment5.c

/*
Name of Program: EECS 348 Assignment1
Author: Logan Whitt
KUID: 3152587

Description: asks for a file path to list of Email instructions and creates a program that iterates through a CEO's email
Inputs: file path name
Outputs: emails, how many emails

Collaborators: Geeks for Geeks(tm) for the Max Heap code base, stackoverflow for strcpy solution, 
& ChatGPT for general bug fixing and problem solving
Other Sources: https://stackoverflow.com/questions/44356121/why-am-i-getting-array-initializer-must-be-an-initializer-list-or-string-litera

Creation Date: 10/21/25 - 10/23/25
*/

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <regex.h>
#include <string.h>



struct EMAIL{
    char sender[16];    //sender string (max of 16 characters because nothing accepted that's larger than it)
    char subject_line[222];  //remaining space availble for 255 allocated characters. 255 - (6+16+11) = 222
    char date_str[11];  //date string (always the same format)

    int sender_priority;    //sender priority num
    int date_num;   //date num (year|month|date) (single number)
};

//define the struct Email name
typedef struct EMAIL Email;


// BEGINNING OF HEAP
struct Heap{
    Email* arr;
    int size;
    int capacity;
};

// define the struct Heap name
typedef struct Heap Heap;

// forward declarations
Heap* create_heap(int capacity, Email* arr);
void _rec_insert(Heap* heap, int index);
void max_heapify(Heap* heap, int index);
void insert(Heap* heap, Email input);
void delete_node(Heap* heap);
Email extract_max_from_heap(Heap* heap);
void print_heap(Heap* heap);
bool is_email_greater_than_other(Email base, Email other);
bool is_date_greater_than_other(int base_date, int other_date);

// Define a create_heap function
Heap* create_heap(int capacity, Email* emails)
{
    // Allocating memory to heap heap
    Heap* heap = malloc(sizeof(Heap));

    // Checking if memory is allocated to heap or not
    if (heap == NULL) {
        printf("Memory error");
        return NULL;
    }
    // set the values to size and capacity
    heap->size = 0;
    heap->capacity = capacity;

    // Allocating memory to array
    heap->arr = malloc(capacity * sizeof(Email));

    // Checking if memory is allocated to heap or not
    if (heap->arr == NULL) {
        printf("Memory error");
        free(heap);
        return NULL;
    }
    if (emails != NULL){
        int i;  //index
        for (i = 0; i < capacity; i++) {
            heap->arr[i] = emails[i];
        }

        heap->size = i;
        i = (heap->size - 2) / 2;   //
        while (i >= 0) {
            max_heapify(heap, i);
            i--;
        }
    }
    return heap;//return heap initalized
}

// Define a insert function
void insert(Heap* heap, Email email)
{
    //is the heap full
    if (heap->size < heap->capacity) {
        // Inserting data into an array
        heap->arr[heap->size] = email;
        // Calling maxHeapify_bottom_up function
        _rec_insert(heap, heap->size);
        // Incrementing size of array
        heap->size++;
    }
    
    return;
}

void delete_node(Heap* heap)
{
    Email delete_item = {"", "", "", 0, 0};

    // Checking if the heap is empty or not
    if (heap->size == 0) {
        printf("\nHeap id empty.");
        return;
    }

    // Store the node in delete_item that
    // is to be deleted.
    delete_item = heap->arr[0];

    // Replace the deleted node with the last node
    heap->arr[0] = heap->arr[heap->size - 1];
    // Decrement the size of heap
    heap->size--;

    // Call maxheapify_top_down for 0th index
    // to maintain the heap property
    max_heapify(heap, 0);
}

// Defining maxHeapify_bottom_up function
void _rec_insert(Heap* heap, int index)
{

    // Store parent of element at index
    // in parent variable
    int parent = (index - 1) / 2;

    if (is_email_greater_than_other(heap->arr[index], heap->arr[parent])) {
        // Swapping when child is smaller
        // than parent element
        Email temp = heap->arr[parent];
        heap->arr[parent] = heap->arr[index];
        heap->arr[index] = temp;

        // Recursively calling maxHeapify_bottom_up
        _rec_insert(heap, parent);
    }
}

//a heapify functyion
void max_heapify(Heap* heap, int index)
{
    int left = index * 2 + 1;   //get the left child index
    int right = index * 2 + 2;  //get the right child index
    int max = index;    //initalize max at the given index

    // Checking whether our left or child element
    // is at right index of not to avoid index error
    if (left >= heap->size || left < 0)
        left = -1;
    if (right >= heap->size || right < 0)
        right = -1;

    // store left or right element in max if
    // any of these is smaller that its parent
    if (left != -1 && is_email_greater_than_other(heap->arr[left], heap->arr[max]))
        //is left index valid AND is what's at the left index greater than the current max
        max = left; //set max to left
    if (right != -1 && is_email_greater_than_other(heap->arr[right], heap->arr[max]))
        //is right index valid AND is what's at the left index greater than the current max
        max = right;       //set max to right
        //also, if max was set to left, check if right is greater

    // Swapping the nodes
    if (max != index) {
        Email temp = heap->arr[max];    //get the current "max" (which is now lesser)
        heap->arr[max] = heap->arr[index];  //set the max index to the swapped index
        heap->arr[index] = temp;    //set that swapped index to what the original "max" was

        // recursively calling for their child elements
        // to maintain max heap
        max_heapify(heap, max);
    }
}

Email extract_max_from_heap(Heap* heap)
{
    Email delete_item = {"", "", "", 0, 0};

    // Checking if the heap is empty or not
    if (heap->size == 0) {
        printf("\nHeap id empty.");
        return delete_item;
    }

    // Store the node in delete_item that
    // is to be deleted.
    delete_item = heap->arr[0];

    // Replace the deleted node with the last node
    heap->arr[0] = heap->arr[heap->size - 1];
    // Decrement the size of heap
    heap->size--;

    // Call maxheapify_top_down for 0th index
    // to maintain the heap property
    max_heapify(heap, 0);
    return delete_item;
}

void print_heap(Heap* heap)
{
    printf("\n");
    for (int i = 0; i < heap->size; i++) {
        printf("(%s, %s, %s, %d, %d) ", heap->arr[i].sender, heap->arr[i].subject_line, heap->arr[i].date_str, heap->arr[i].sender_priority, heap->arr[i].date_num);
    }
    printf("\n");
}

void print_top_entry_in_heap(Heap* heap){


    printf("\nSender: %s", heap->arr[0].sender);    //print top email sender
    printf("\nSubject: %s", heap->arr[0].subject_line); //print top email subject line
    printf("\nDate: %s", heap->arr[0].date_str);    //print top email date string
    printf("\n");
    return;

}

bool is_email_greater_than_other(Email base, Email other){
    if (base.sender_priority > other.sender_priority){  //is the base email's sender priority greater than the other's email
        return true;    //is is GREATER, return true
    }else if (base.sender_priority < other.sender_priority){    //is the base email's sender priority less than the other's email
        return false;   //it is LESSER, return false
    }else{  //are they the SAME
        //go to the date
        if (is_date_greater_than_other(base.date_num, other.date_num)){ //check the dates
            return true;    //if the base date was greater than the other date, return true
        }else{  //it is not
            return false;   //return false
        }

    }
}

bool is_date_greater_than_other(int base_date, int other_date){
    if (base_date > other_date){    //is the date greater than the other date
        return true;    //return true
    }else{  //it is not
        return false;   //return false
        //if they are both the same, just say it's not greater
    }

    //this works because of the format of year|month|date
    //if the year is off, then one will be greater,
    //if the date is off, then one will be greater,
    //etc.

}

// END OF HEAP


int get_date_int_from_date_str(char date_str[11]){
    // date_str format: "MM-DD-YYYY"
    int month = (date_str[0] - '0') * 10 + (date_str[1] - '0');
    int day   = (date_str[3] - '0') * 10 + (date_str[4] - '0');
    int year  = (date_str[6] - '0') * 1000
              + (date_str[7] - '0') * 100
              + (date_str[8] - '0') * 10
              + (date_str[9] - '0');

    int date_int = year * 10000;    //apply the year to date_int
    date_int = date_int + month * 100;  //apply the month to date_int
    date_int = date_int + day;     //apply the date to date_int

    //printf("\n Date Int: %d", date_int);
    return date_int;    //return date_int
}

int get_priority_num(char sender[16]){

    int priority_num;
    if (strcmp(sender, "Boss") == 0){   //if the sender is Boss
        priority_num = 4;
    }else if (strcmp(sender, "Subordinate") == 0){  //if the sender is Subordinate
        priority_num = 3;
    }else if (strcmp(sender, "Peer") == 0){ //if the sender is Peer
        priority_num = 2;
    }else if (strcmp(sender, "ImportantPerson") == 0){  //if the sender is ImportantPerson
        priority_num = 1;
    }else if (strcmp(sender, "OtherPerson") == 0){  //if the sender is OtherPerson
        priority_num = 0;
    }else{
        priority_num = -1;
    }

    return priority_num;
}

Email create_email(char email_string[249]){
    Email email;

    char sender[16];    //initalize sender string
    char subject_line[222]; //initalize subject_line string
    char date_str[11];  //initalize date_str
    int priority_num = -1;   //initalize priority_num
    int date_int = -1;  //initalize date_int

    char *tokens = strtok(email_string, ",");   //initalize topens
    for (int i = 0; i < 3; i++){
        
        if (i == 0){
            strcpy(sender, tokens);     
            //printf("\nSender: %s", sender);
        }else if (i == 1){
            strcpy(subject_line, tokens);
            //printf("\nSubject line: %s", subject_line);
        }else if (i == 2){
            strcpy(date_str, tokens);
            //printf("\nDate String: %s", date_str);
            
        }else{
            printf("There's more...");

        }
        tokens = strtok(NULL, ","); //iterate through the remaining commas
    }
    
    date_int = get_date_int_from_date_str(date_str);    //get the date int
    priority_num = get_priority_num(sender);    //get the priority number

    strcpy(email.sender, sender);   //copy sender to email struct sender
    strcpy(email.subject_line, subject_line);   //copy subject_line to email struct subject_line
    strcpy(email.date_str, date_str);   //copy date_str to email struct date_str
    email.date_num = date_int;  //assign date_num to email date_num
    email.sender_priority = priority_num;   //assign priority_num to sender_priority

    return email;       //return this email type
}

void read_operation(Heap* email_heap, char total_string[255]){
    char operation[6];  //initalize the operation for 5 characters + \0
    char everything_else[251] = ""; //initalize everything for 250 characters + \0

    int assignments = sscanf(total_string, "%5s %250[^\n]", operation, everything_else);    //scan for the operations and assign it to operation.
    //assign everything else to everything_else
    
    //printf("\nOperation: %s\nEverything Else: %s",operation, everything_else);

    if (strcmp(operation, "EMAIL") == 0){
        Email new_email = create_email(everything_else);
        insert(email_heap, new_email);
    }
    else if (strcmp(operation, "COUNT") == 0){
        int count = email_heap->size;
        if (count != 1){    //if the size is not equal to 1
            printf("\nThere are %d emails in the heap.", count);    //print the count of the heap
        }else{  //it is equal to 1
            printf("\nThere is 1 email in the heap.");  //proper grammer time
        }
    }
    else if (strcmp(operation, "NEXT") == 0){
        int count = email_heap -> size;
        if (count > 0){ //if the size is greater than 0
            print_top_entry_in_heap(email_heap); //print top entry in heap
        }
    }
    else if (strcmp(operation, "READ") == 0){
        int count = email_heap->size;   //get current size of heap
        if (count > 0){ //if the size is greater than 0
            extract_max_from_heap(email_heap);  //remove the top email from the heap
        }
    }
    else {
        printf("Unknown operation: %s\n", operation);
    }

    return;
    
}


void executive(){
    FILE *fptr;
    

    char user_file_path[1028];
    printf("What's the file path?:\n");
    scanf(" %1027s", user_file_path);

    //open the file in read mode
    fptr = fopen(user_file_path, "r");

    if (!fptr) {
        printf("Error: could not open file at '%s'\n", user_file_path);
        return;
    }

    Heap* email_heap = create_heap(1024, NULL);

    //initalize variable to store contents of file
    char operation_string[255];

    //read the content and store it in myString
    while(fgets(operation_string, 255, fptr)){
        //Print the file content
        //printf("%s", operation_string);
        read_operation(email_heap, operation_string);
    }

    //Close the file
    fclose(fptr);
    print_heap(email_heap);

    free(email_heap->arr); //free the email memory
    free(email_heap);   //free the email heap
}

int main(){
    executive();
}










/*
void test_email_function(){
    //executive();
    Email emails[5] = {
        {"Boss", "Meeting Tomorrow", "20251022", 4, 20251022},
        {"Subordinate", "Project Update", "20231015", 2, 20231015},
        {"Peer", "Report Submission", "20250901", 3, 20250901},
        {"ImportantPerson", "Weekend Plans", "20231020", 0, 20231020},
        {"OtherPerson", "Urgent Request", "20251021", 1, 20251021}
    };
    Heap* hp = create_heap(5, emails);

    print_heap(hp);
    Email max = extract_max_from_heap(hp);
    print_heap(hp);
    return;
}*/