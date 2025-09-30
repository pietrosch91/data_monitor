#ifndef __DATABASE
#define __DATABASE
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <vector>
#include <cstring>
#include <pugixml.hpp>
#include "ChannelSettings.h"
#include "DB_Entry.h"

using namespace std;
using namespace pugi;



/*! \brief Class managing an entire DataBase of Boards with settings. Allows I/O to/from a standardized XML file.*/
class DataBase{
public:
/*! \brief Vector of the database entries (each representing a physical board */
    std::vector<DB_Entry> Entries;
/*! \brief Internal name of the DataBase (for multi- database management)*/
    char DBname[300];
/*! \brief Indicate if the Comment variable is set or not*/
    bool has_comment;
/*! \brief Note added to the database*/
    char Comment[2000];
    //local variable to hold the outgoing messages
/*! \brief Internal variable used to store the length of the outgoing message printed in OutputMsg*/
    uint32_t MsgLen;
/*! \brief Internal variable storing the messages ready to be sent via ZMQ*/
    char OutputMsg[10000];

//     static char* HOME;
//     static bool homeset;
/*! \brief Returns the actual subdirectory in which the database files are saved. Refers to <b>FileManager::UsrConfDir</b> */
    char* DB_DIR();    
//     xml_document doc;
/*! \brief Initializes a new database named <b>name</b> and loads its information from the file named <b>name.xml</b> in the Database save directory*/   
    DataBase(char *name=nullptr);
/*! \brief Reloads the database from the file <b>name.xml</b> in the Database save directory. Returns the number of entries.*/
    int32_t LoadDBASE(char *name);
/*! \brief Sets the Comment variable to comment*/
    void SetComment(char* comment);
/*! \brief Automatic loading from the XML file named <b>DBname</b>.xml from the Database save directory. Returns the number of entries.*/ 
    int32_t LoadFromXML();
/*! \brief Loads DBASE from an xml file in the specified folder. Returns the number of entries.*/
    int32_t LoadFromFolder(char *filename);
/*! \brief Resets the Database to create an empty one with name <b>dname</b>. The new database is saved to a proper XML file*/
    void InitializeNew(char *dname);
/*! \brief Empties the database and, if <b>newname!=nullptr</b>, changes its name*/
    void Reset(char *newname=nullptr);
/*! \brief Dumps the Database to std output*/       
    void Print();
/*! \brief Saves the database in XML format. If extname is not given, the output name is automatically generated as <b>DBName.xml</b> in  the  Database save directory. Otherwise extname is used as full path without modifications.*/
    void PrintToXML(char *extname=nullptr);    
    //Funzioni di Editing
    //Add Entry
/*! \brief Verifies the presence of an entry with id==<b>ID</b>. Returns the index of the entry or <b>-1</b> if not found.*/
    int32_t IDpresent(uint32_t ID);
/*! \brief Adds a new board entry with the channel mask defined by chlist. Each character in chlist defines the type of FEE board connected to the channel following the rule:
 * <ul>
 * <li> <b>c[i]=b/B</b> => channel[i] is a FEE BOLOGNA type</li>
 * <li> <b>c[i]=f/F</b> => channel[i] is a FEE FIRENZE type</li>
 * <li> other => channel[i] is empty</li>
 * </ul> */
    void AddEntry(char *chlist);
/*! \brief Adds a new board entry with the channel mask defined by chlist and the serial number initialized to SN. Each character in chlist defines the type of FEE board connected to the channel following the rule:
 * <ul>
 * <li> <b>c[i]=b/B</b> => channel[i] is a FEE BOLOGNA type</li>
 * <li> <b>c[i]=f/F</b> => channel[i] is a FEE FIRENZE type</li>
 * <li> other => channel[i] is empty</li>
 * </ul> */
    void AddEntry(char *chlist,uint32_t SN);
/*! \brief Creates a new entry and initializes it from a dispatch string ( the string containing all the board infos used to send infos via ZMQ )*/
    void AddFromDispatchString(char *dispstr);
    //Delete Entry
/*! \brief Removes the entry with ID=<b>EntryID</b> if present*/
    void DeleteEntry(uint32_t EntryID);    
//Get Entry General
/*! \brief Prepares the general info of the board EntryID for printing/sending via ZMQ. The output string is saved in Outputmsg and MsgLen is set accordingly. If the board is not found OutputMsg is set to "NotFound"*/
void GetGeneralInfo(uint32_t EntryID);
//Set Entry General
/*! \brief Sets the general info of the board EntryID from the string str. The answer to the request is saved in Outputmsg and MsgLen is set accordingly. If the board is not found OutputMsg is set to "NotFound"*/
void SetGeneralInfo(uint32_t EntryID,char *str);
/*! \brief Prepares the "dispatch string of the board EntryID for printing/sending via ZMQ. The output string is saved in Outputmsg and MsgLen is set accordingly. The board is accessed by Index rather then by ID*/
void DispatchBoardInfo(uint32_t nb);
//Get Channel
/*! \brief Prepares the info of the channel chan on board EntryID for printing/sending via ZMQ. The output string is saved in Outputmsg and MsgLen is set accordingly. If the channel is not found OutputMsg is set to "NotFound"*/
void GetChannelInfo(uint32_t EntryID,uint32_t chan);
//Set Channel
/*! \brief Sets the info of the channel chan on board EntryID from the string src. The answer to the request is saved in Outputmsg and MsgLen is set accordingly. If the channel is not found OutputMsg is set to "NotFound"*/
void SetChannelInfo(uint32_t EntryID,uint32_t chan,char *src);
//Get DB_Structure //For Tree Building
//Unico messaggione
//Group1_ID COUNT ID0 Desc0 ID1 Desc1 etc... Group2_ID COUNT etc....
/*! \brief Prints the overall structure of the database in OutputMsg and sets the MsgLen accordingly. Returns MsgLen. The output string is formatted as follows:<br>
 * GR_NAME0  GR_COUNT0 BOARD_ID0 BOARD_NAME0 BOARD_ID1 BOARD NAME1 ... GR_NAME1 GR_COUNT1 ...<br>
 * where:
 * <ul>
 * <li> <b>GR_NAME</b>X is the name of the group of boards (defined in DB_Entry.cxx)</li>
 * <li> <b>GR_COUNT</b>X is the number of boards in the group</li>
 * <li> <b>BOARD_ID</b>X and <b>BOARD_NAME</b>X are the ID and NAME of a single board entry</li>
 * </ul> */
uint32_t Get_Structure();
/*! \brief Returns the number of entries in the database*/
uint32_t GetEntries();    
};

#endif
