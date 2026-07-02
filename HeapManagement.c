//Arvind Pandey 
//BT24CSE126
//Used Techniques :

//  First Fit
//  Block splitting
//  Coalescing
//  OS memory request simulation
//  Multiple allocations
//  Memory expansion



#include <stdio.h>
#include <stdlib.h>

typedef struct Block
{
    int size;
    int free;
    struct Block* next;

} Block;



Block* head = NULL;  //Global



//  Initialize heap 
void initHeap(int size)
{
    head = (Block*)malloc(sizeof(Block));
    head->size = size;
    head->free = 1;
    head->next = NULL;
}



// Display heap 
void displayHeap()
{
    Block* curr = head;

    printf("\nHeap Blocks:\n");

    while(curr != NULL)
    {
        printf("[Size:%d | %s] -> ",curr->size, curr->free ? "Free" : "Used");

        curr = curr->next;
    }

    printf("NULL\n");
}



// Request memory from OS (simulation)
void requestMemoryFromOS(int size)
{
    printf("\nAllocator: Memory insufficient!\n");
    printf("Allocator: malloc was about to fail...\n");
    printf("Allocator: Requesting OS for more memory...\n");

    printf("OS: Processing request...\n");
    printf("OS: Granted %d units of memory.\n", size);

    Block* newBlock = (Block*)malloc(sizeof(Block));
    newBlock->size = size;
    newBlock->free = 1;
    newBlock->next = NULL;

    Block* curr = head;

    while(curr->next != NULL)
        curr = curr->next;

    curr->next = newBlock;

    printf("Allocator: New memory block added to heap.\n\n");
}



// Allocate using First Fit
Block* allocate(int size)
{
    Block* curr = head;

    while(curr != NULL)
    {
        if(curr->free && curr->size >= size)
        {
            if(curr->size > size)
            {
                Block* newBlock = (Block*)malloc(sizeof(Block));

                newBlock->size = curr->size - size;
                newBlock->free = 1;
                newBlock->next = curr->next;

                curr->size = size;
                curr->next = newBlock;
            }

            curr->free = 0;

            printf("Allocated %d units\n", size);
            return curr;
        }

        curr = curr->next;
    }

    //If allocation fails, so call the OS
    requestMemoryFromOS(size + 100);

    // retry allocation 
    return allocate(size);
}



// Merge adjacent free blocks 
void merge()
{
    Block* curr = head;

    while(curr != NULL && curr->next != NULL)
    {
        if(curr->free && curr->next->free)
        {
            curr->size += curr->next->size;

            Block* temp = curr->next;
            curr->next = temp->next;

            free(temp);
        }
        else
        {
            curr = curr->next;
        }
    }
}



// Free block
void freeBlock(Block* ptr)
{
    if(ptr == NULL)
        return;

    ptr->free = 1;

    printf("Block freed\n");

    merge();
}

int main()
{
    int heapSize;
    int choice;
    int size;

    printf("Enter initial heap size: ");
    scanf("%d", &heapSize);

    initHeap(heapSize);

    Block* allocated[100];
    int count = 0;

    while(1)
    {
        printf("\n1. Allocate Memory\n");
        printf("2. Free Memory\n");
        printf("3. Display Heap\n");
        printf("4. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                printf("Enter memory size to allocate: ");
                scanf("%d", &size);

                allocated[count] = allocate(size);

                if(allocated[count] != NULL)
                    count++;

                break;

            case 2:
                if(count == 0)
                {
                    printf("No allocated blocks.\n");
                    break;
                }

                printf("Freeing last allocated block...\n");
                freeBlock(allocated[count-1]);
                count--;

                break;

            case 3:
                displayHeap();
                break;

            case 4:
                exit(0);

            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}


// Other ways : Buddy system(2^k or Fibonacci)