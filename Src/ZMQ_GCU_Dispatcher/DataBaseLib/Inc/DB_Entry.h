#ifndef __DBENTRY
#define __DBENTRY
#include <cstdio>
#include <cstring>
#include <iostream>
#include <sstream>
#include <pugixml.hpp>
#include "ChannelSettings.h"

using namespace std;
using namespace pugi;

#define N_GROUPS 5
/*! \brief List of available groups:<ul>
 * <li>Unassigned</li>
 * <li>RingCounter</li>
 * <li>Garfield_FW</li>
 * <li>Garfield_BW</li>
 * <li>Other</li>
 * </ul>*/
extern std::string GroupNames[N_GROUPS];

/*! \brief Class managing a single BOARD with all its informations and settings*/
class DB_Entry{
public:
/*! \brief Board ID (string version)*/
    char ID[10];
/*! \brief Integer ID assigned to the BOARD entry at creation*/
    uint32_t IDHEX;
/*! \brief Serial number of the BOARD (used to recover connection infos)*/
    uint32_t MOBO_Serial;
/*! \brief VSN of the board used to TAG the Board Data in the binary output*/
    uint32_t VSN;
/*! \brief Name of the board for reading purposes*/
    char Descr[200];
/*! \brief Group name of the group the board belongs to. Must be one of the available groups.*/
    char Group[100];
/*! \brief ID of the group the board belongs to*/
    uint32_t GroupID;
/*! \brief Integer flag indicating if the board is to be enabled for acquisition or not.*/
    uint32_t enabled;
/*! \brief Bitmask for the currently equipped FEE. Each bit determines the fullness of the corresponding channel*/
    uint32_t channel_mask;
/*! \brief List of the channel types. Each character codes a single channel:
 * <ul>
 * <li> <b>chantp[i]=B</b> => channel[i] is a FEE BOLOGNA type</li>
 * <li> <b>chantp[i]=F</b> => channel[i] is a FEE FIRENZE type</li>
 * <li> <b>chantp[i]=-</b> => channel[i] is empty</li>
 * </ul> */
    char chantp[8];
/*! \brief Pointers to the instances holding the single channel data*/
    ChannelSettings channels[8];

/*! \brief Returns the mask of the actually enabled channels*/
    uint32_t GetOnlineMask();
/*! \brief Sets the enabled status of each channel according to <b>mask</b>*/
    void SetOnlineMask(uint32_t mask);
/*! \brief Builds the <b>chantp</b> string depending on the channels type and the <b>channel_mask</b>*/
    void BuildChanType();
/*! \brief Assigns the types to channels and build the <b>channel_mask</b> depending on the <b>chantp</b> string*/
    void SetChanType();
/*! \brief Assigns the <b>GroupID</b> starting from the name of the group stored in <b>Group</b>*/        
    void FindGroup();        
/*! \brief Generates a random 32 bit ID and initializes the <b>ID</b> and <b>IDHEX</b> variables. Returns the ID value.*/
    uint32_t GenerateID();
/*! \brief Default Board constructor. The board is created with no channels, named "Empty" and assigned to group "Unassigned".*/    
    DB_Entry();

    ~DB_Entry();
/*! \brief Return true if the <b>enabled</b> flag is non-zero.*/
    bool Is_ON();
/*! \brief Tests the <b>channel_mask</b> variable to determine if channel <b>ch</b> is mounted or empty. Returns <b>true</b> if present.*/
    bool Present(uint32_t ch);
        
    //Print to XML
/*! \brief Service function to dump a numeric variable to an XML file. Output line is <br>
 * \<vname\>val\</vname\> <br>
 * preceded by <b>nindent</b> tabbings for indentation*/
    void PrintXMLVar(FILE *f,uint32_t val, char *vname,int8_t nindent);
/*! \brief Service function to dump a string variable to an XML file. Output line is <br>
 * \<vname\>val\</vname\> <br>
 * preceded by <b>nindent</b> tabbings for indentation*/
    void PrintXMLVar(FILE *f,char* val, char *vname,int8_t nindent);
/*! \brief Dumps the data structure to terminal. Each line is indentated <b>skip</b> times.*/
    void Print(int8_t skip);
    //for the dispatcher    
/*! \brief Prints a formatted string with the board data at dest. Returns the pointer at the last character written. */
    char* DispatchBoardInfo(char *dest);
        //from the dispatcher
/*! \brief Recovers info from a string formatted by DispatchBoardInfo*/
    void SetFromDispatchString(char *dispstring);
/*! \brief Recovers channel types info from a string formatted by DispatchBoardInfo and stores them to dest*/
    static void GetChanTypesFromDispatchString(char *dispstring,char* dest);
/*! \brief Recovers the SerialNumber info from a string formatted by DispatchBoardInfo and returns it*/
    static uint32_t GetMoboSNFromDispatchString(char *dispstring);
/*! \brief Prepares a dispatchable string with the general infos. The string is stored in <b>dest</b> and the length is returned.*/
    uint32_t GetGeneralInfo(char* dest);
/*! \brief Sets the general infos from a dispatchable string. The answer is stored in <b>dest</b> and the length is returned.*/    
    uint32_t SetGeneralInfo(char* src,char* dest);
/*! \brief Prepares a dispatchable string with the infos of channel chan. The string is stored in <b>dest</b> and the length is returned.*/
    uint32_t GetChannelInfo(uint32_t chan,char* dest);
/*! \brief Sets channel chan infos from a dispatchable string. The answer is stored in <b>dest</b> and the length is returned.*/
    uint32_t SetChannelInfo(uint32_t chan,char *src,char* dest);
/*! \brief Writes the whole structure to file <b>f</b> indenting each line <b>nindent</b> times.*/    
    void PrintXML(FILE *f,int8_t nindent);
    //Set from XML NODE
/*! \brief Recovers info from an XML NODE read from file. Called recursively from DataBase::LoadFromXML*/
    void SetFromXML(xml_node topnode);
};
        
#endif    
