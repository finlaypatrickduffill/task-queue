#include "main.h"
#include "Utilities.h"
#include "shader_s.h"
#include "stb_image.h"
#include "Network.h"

int nudge = 0;
int findindex = 6;

#define movedistance 0.5
using namespace std;
#define game_state_off 42

char i;

bool tacked_south, tacked_north, tacked_east, tacked_west = false;

int main( int argc, char* args[] )
{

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
    /* Try ports in the range {CHAT_PORT - CHAT_PORT+10} */
    for ( i=0; (udpsock == NULL) && i<1338; ++i ) {
        udpsock = SDLNet_UDP_Open(1338+i);
    }
    if ( udpsock == NULL ) {
        SDLNet_TCP_Close(tcpsock);
        tcpsock = NULL;
        printf("Couldn't create UDP endpoint\n");
    }

    /* Allocate the socket set for polling the network */
    socketset = SDLNet_AllocSocketSet(2);
    if ( socketset == NULL ) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,
                     "Couldn't create socket set: %s\n",
                     SDLNet_GetError());
    }
    SDLNet_TCP_AddSocket(socketset, tcpsock);
    SDLNet_UDP_AddSocket(socketset, udpsock);

    printf("This is an SDL_net test designed to gauge the effectiveness of a task queue containing instructions for actions such as walking and talking on a network-enabled game (...) ", ip_address_input);

	return 0;
}
