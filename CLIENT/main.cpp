#include "main.h"
#include "Utilities.h"
#include "shader_s.h"
#include "stb_image.h"
#include "Network.h"

#define TQUEUE_LENGTH 2000

    // ----------------------------------------------------------------------------- //
    // Macros for descriptions of tasks in the queue, when they begin and end        //
    // ----------------------------------------------------------------------------- //

    // Beginning about an instruction about a debug walk

#define TQUEUE_BLOCK_WALK_BEGIN 1

    // Direction of a debug walk

#define TQUEUE_BLOCK_WALK_DIR_LEFT 2
#define TQUEUE_BLOCK_WALK_DIR_RIGHT 3
#define TQUEUE_BLOCK_WALK_DIR_UP 4
#define TQUEUE_BLOCK_WALK_DIR_DOWN 5

    // Termination of an debug walk instruction

#define TQUEUE_BLOCK_TERMINATION 6

    // I'm labelling tasks with a length of 4 as TASK_SIMPLE for some reason

#define TASK_SIMPLE 4

    // 200 is intended as the maximum instruction length (in chars)

#define MAX_INSTRUCTION_LENGTH 200

    // It might be necessary for the  start of the task queue to not be hardcoded as 0 in the future and this might help

#define TQUEUE_BEGINNING_POINT 0

int nudge = 0;
int findindex = 6;

#define movedistance 0.5
using namespace std;
#define game_state_off 42

int xy = 0;

// Task queue

char task_queue[TQUEUE_LENGTH];

char i;

bool tacked_south, tacked_north, tacked_east, tacked_west = false;

void establish_connection () {

}

void Add_LWalk_Event() {

     for (int task_queue_position = 0;  task_queue_position != 5; task_queue_position++)
     {
         if (task_queue[task_queue_position] == 0)
         {
             task_queue[task_queue_position] = TQUEUE_BLOCK_WALK_BEGIN;
             task_queue[task_queue_position + 1] = TQUEUE_BLOCK_WALK_DIR_LEFT;
             task_queue[task_queue_position + 2] = TQUEUE_BLOCK_TERMINATION;

             printf("A new instruction was added to the queue reading [%d %d %d] task queue position is %d\n", task_queue[task_queue_position],
                    task_queue[task_queue_position + 1],
                    task_queue[task_queue_position + 2], task_queue_position);

         }
     }
     printf("Debug walk event instruction created. \n");
     printf("Beginning of the queue reads [%d %d %d] \n", task_queue[0],
                    task_queue[1],
                    task_queue[2]);
}

// This function sends the next task

void send_next_task() {

    char finalsend[MAX_INSTRUCTION_LENGTH];

// Write to console what's happening

    if (task_queue[TQUEUE_BEGINNING_POINT] !=  0)
  {
      printf("Trying to send the next instruction in the task queue...\n");
    if (task_queue[TQUEUE_BEGINNING_POINT] == TQUEUE_BLOCK_WALK_BEGIN)
    {
        task_queue[TQUEUE_BEGINNING_POINT] = TQUEUE_BLOCK_WALK_BEGIN;
        task_queue[TQUEUE_BEGINNING_POINT + 1] = TQUEUE_BLOCK_WALK_DIR_LEFT;
        task_queue[TQUEUE_BEGINNING_POINT + 2] = TQUEUE_BLOCK_TERMINATION;
        SDLNet_TCP_Send(tcpsock, finalsend, TASK_SIMPLE);
    }
  }
}

       //__________________________
Uint32 Create_Five_Walk_Events(Uint32 Interval, void*) {


    // ---------------------------------------- //
    // Check if the task queue is empty         //
    // ---------------------------------------- //
    if (task_queue[TQUEUE_BEGINNING_POINT] == 0)
      {
            Add_LWalk_Event();
      }
      else
      {
            printf("Task queue isn't cleared so new events won't be created. \n");
            printf("Next simple instruction reads: [%d %d %d %d] dd. \n", task_queue[TQUEUE_BEGINNING_POINT],task_queue[TQUEUE_BEGINNING_POINT+1],task_queue[TQUEUE_BEGINNING_POINT+2],task_queue[TQUEUE_BEGINNING_POINT+3]);
      }

      send_next_task();

        return 1002;
}

int main( int argc, char* args[] )
{

    // ------------------------------------------------------------------- //
    // Setting all task queue array values to a terminating value          //
    // ------------------------------------------------------------------- //

    printf("Setting all task queue array values to a terminating value...\n ");
    for (int ink = 0; ink <= TQUEUE_LENGTH; ink++)
    {
        task_queue[ink] = 0;
    }

    // ------------------------- //
    // Starting SDL_net          //
    // ------------------------- //

    if ( SDLNet_Init() < 0 ) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,
                     "Couldn't initialize net: %s\n",
                     SDLNet_GetError());
        SDL_Quit();
        exit(1);
    }

    printf("SDL_net initialized\n");
    cout << "Enter the IP address to connect to:" << endl;
    cin >> ip_address_input;
    cout << "Enter a forwarded port to use:" << endl;
    cin >> port_input;

    int myInt(std::stoi(port_input));
    uint16_t myInt16(0);

    if (myInt <= static_cast<int>(UINT16_MAX) && myInt >=0) {
    myInt16 = static_cast<uint16_t>(myInt);
    }
    else {
        std::cout << "Couldn't convert string properly\n";
    }

    // ------------------------- //
    // Establishing a connection //
    // ------------------------- //

    server = ip_address_input.c_str();

    printf("Trying to connect to %s ... ", server);

    SDLNet_ResolveHost(&serverIP, server, 1338);
    if ( serverIP.host == INADDR_NONE ) {
        printf("Couldn't resolve hostname\n");
    } else {
        /* If we fail, it's okay, the GUI shows the problem */
        tcpsock = SDLNet_TCP_Open(&serverIP);
        if ( tcpsock == NULL ) {
            printf("Connect failed\n");
            return 0;
        } else {
            printf("Connected\n");
        }
    }

    for ( i=0; (udpsock == NULL) && i<1338; ++i ) {
        udpsock = SDLNet_UDP_Open(1338+i);
    }
    if ( udpsock == NULL ) {
        SDLNet_TCP_Close(tcpsock);
        tcpsock = NULL;
        printf("Couldn't create UDP endpoint\n");
    }

    socketset = SDLNet_AllocSocketSet(2);
    if ( socketset == NULL ) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,
                     "Couldn't create socket set: %s\n",
                     SDLNet_GetError());
    }
    SDLNet_TCP_AddSocket(socketset, tcpsock);
    SDLNet_UDP_AddSocket(socketset, udpsock);

    printf("This is an SDL_net test designed to gauge the effectiveness of a task queue containing instructions for actions such as walking and talking on a network-enabled game (...) \n", ip_address_input);

    SDL_Delay(30);

    // -------------------------------------- //
    // A timer to automatically create events //
    // -------------------------------------- //

    SDL_AddTimer(1000, Create_Five_Walk_Events, nullptr);

    while( game_state_systems != game_state_off )
		{

    // Network is handled first?

    HandleNet();

		}

}
