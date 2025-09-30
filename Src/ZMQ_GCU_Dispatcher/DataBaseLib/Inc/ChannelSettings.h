#ifndef __CHSET
#define __CHSET

#include <cstdio>
#include <cstring>
#include <cstdint>
#include <iostream>
#include <sstream>
#include <pugixml.hpp>

//XML parsing library
using namespace pugi;

//Channel types
#define TYPE_FI 0
#define TYPE_BO 1

//Algo lists
#define ALGO_CSI_PSA_CFD 0
#define ALGO_PHOSW_GATE_ABC_CFD 1
#define ALGO_PHOSW_GATE_ABC_CFD_SYNC 2
#define ALGO_SI_SHAP_CFD_RISE_SYNC 3
#define ALGO_SI_SHAP_CFD_RISE 4
#define ALGO_USTRIP 5
#define ALGO_BITPATTERN 6
#define ALGO_SI_SHAP_CFD_RISE_SMOOTH 7
#define ALGO_SI_SHAP_CFD_RISE_SMOOTH_SYNC 8

#define DSP_POLARITY_POSITIVE               0
#define DSP_POLARITY_NEGATIVE               1

#define DSP_TRIGMODE_DISABLED               0
#define DSP_TRIGMODE_EXTERNAL_OUT_DIGITAL   1
#define DSP_TRIGMODE_INTERNAL_OUT_DIGITAL   2
#define DSP_TRIGMODE_EXTERNAL_OUT_EXTERNAL  3

#define DSP_SPLINE_NO_AVERAGE               4
#define DSP_SPLINE_2SAMPLES_AVERAGE         0
#define DSP_SPLINE_4SAMPLES_AVERAGE         1
#define DSP_SPLINE_8SAMPLES_AVERAGE         2

#define DSP_INTERP_STD_SPLINE               0
#define DSP_INTERP_SMOOTH_SPLINE_0_5        1
#define DSP_INTERP_SMOOTH_SPLINE_1_0        2
#define DSP_INTERP_SMOOTH_SPLINE_2_0        3

// #define DSP_RECON_NORMAL                    0
#define DSP_RECON_DERIVATIVE                0
#define DSP_RECON_DERIVATIVE_PZC            1

#define DSP_INPUT_HIGH_GAIN                 0
#define DSP_INPUT_LOW_GAIN                  1
#define DSP_INPUT_RF                        2
#define DSP_INPUT_COUPLED_CHANNEL           3

/*! \brief Class managing a single channel parameters and infos*/
class ChannelSettings {
public:
/*! \brief Static variable with the counts of the various algorithms lists*/
    static uint16_t algoCount[9];
/*! \brief Static variable with the the various algorithms lists*/
    static uint16_t algoLists[9][8];
    
    
	//FW registersr
    //GENERIC
/*! \brief Channel status (enabled/disabled)*/
    uint32_t ch_enabled;
/*! \brief Channel algo list */
    uint32_t algolist;
/*! \brief Channel TYPE (FI/BO)*/
    uint32_t ch_type;
/*! \brief Software Threshold value*/
    uint32_t SWTHR;
    //BO only    
    uint32_t polarity;
    uint32_t trig_mode;
    uint32_t movav_spl;
    uint32_t Interp_Type;
    uint32_t Rec_Type;
    uint32_t Range;
    uint32_t Spl_Shift;
    uint32_t pretrigger;
	uint32_t Offset;
    uint32_t gain;
    uint32_t trigRT;
    uint32_t trigRTFT;
    uint32_t trigHOLD;
    uint32_t trigTHR;
    uint32_t TrapRT;
    uint32_t TrapRTFT;
    uint32_t TrapTAU_nano; //va bene tenerla intera direi.
    uint32_t TrapSHIFT;
    uint32_t TrapCUT;
    uint32_t TrapPEAK;   
    //FI only
    uint32_t FI_gain;
    uint32_t FI_low;
    uint32_t FI_high;    
    
/*! \brief Prepares a dispatchable string with all the channel settings. The string is saved to <b>dest</b> and the number of character printed is returned.*/
    uint32_t GetChannelInfo(char* dest);
/*! \brief Similar to GetChannelInfo. The string is preceded by the channel number nch. Returns the pointer to the character following the last character written (for concatenated printing of all the channels).*/
    char* DispatchChannelInfo(uint32_t nch, char* dest);
/*! \brief Sets the channel from a string stream. Expects a data structure as the one produced by GetChannelInfo. A check is performed on the channel type, in case of mismatch the reading is aborted and -1 is returned. Returns 0 on success.*/
    int32_t SetFromDispatchString(std::istringstream &iss);
/*! \brief Sets the channel from src. Expects a data structure as the one produced by DispatchChannelInfo. A check is performed on the channel type, in case of mismatch the reading is aborted. The answer to the request is written to dest and the length of the answer is returned.*/
    uint32_t SetChannelInfo(char *src,char *dest);
    //Default ctor
    ChannelSettings();
    
    ~ChannelSettings();
/*! \brief Sets the channel type to BOLOGNA type*/    
    void SetBO();
/*! \brief Sets the channel type to FIRENZE type and initializes the default parameters*/    
    void SetDefault_FI();
/*! \brief Sets the channel type to BOLOGNA type and initializes the default parameters*/        
    void SetDefault_BO();
/*! \brief Sets the channel parameters to default values according to the channel type*/    
    void SetDefault();
/*! \brief Sets the channel type to FIRENZE type*/    
    void SetFI();
/*! \brief Returns true if the channel is BOLOGNA type, false otherwise*/        
    bool Is_BO();
/*! \brief Returns true if the channel is enabled*/
    bool Is_ON();
/*! \deprecated \brief Sets all parameters to 0. Use SetDefault instead*/
    void SetDefaults();
/*! \brief Dumps the data structure to terminal. Each line is indentated <b>skip</b> times. <b>nch</b> is used as channel number.*/
    void Print(int8_t skip,uint32_t nch);
    //Print to XML
/*! \brief Service function to dump a numeric variable to an XML file. Output line is <br>
 * \<vname\>val\</vname\> <br>
 * preceded by <b>nindent</b> tabbings for indentation*/
    void PrintXMLVar(FILE *f,uint32_t val, char *vname,int8_t nindent);
/*! \brief Service function to dump a string variable to an XML file. Output line is <br>
 * \<vname\>val\</vname\> <br>
 * preceded by <b>nindent</b> tabbings for indentation*/
    void PrintXMLVar(FILE *f,char* val, char *vname,int8_t nindent);
/*! \brief Writes the whole structure to file <b>f</b> indenting each line <b>nindent</b> times. <b>nch</b> is used as channel number*/    
    void PrintXML(FILE *f,int8_t nindent,uint32_t nch);
/*! \brief Recovers info from an XML NODE read from file. Called recursively from DB_Entry::SetFromXML*/
    //Set from XML NODE
    void SetFromXML(xml_node topnode);
};
#endif
