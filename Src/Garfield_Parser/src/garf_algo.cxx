
#include "garf_algo.h"
#include "garf_utils.h"

garf_algo::garf_algo(){
    algo_id=0xFF;
    size=0;
    algo_offset=0;
    dati=std::vector<uint16_t>(0);
}


garf_algo::garf_algo(uint32_t algo_header,size_t offset,std::istringstream& iss){
//     printf("Reading ALGO\n");
    algo_offset=offset;
    uint16_t temp=(uint16_t)(algo_header &0xFFFF);
    size=(size_t)(temp & 0xFF);
    algo_id=(uint8_t)((temp>>8) & 0xFF);
    if(algo_id==ALG_ALL_SAMPLES){
//         printf("Found algo 11\n");
        while(true){
            uint32_t tval=read_int(iss);
            if((tval & 0x80000000) != 0){ //VSN END
                iss.unget();
                iss.unget();
                iss.unget();
                iss.unget();
                break;
            }
            dati.push_back((uint16_t)(tval & 0xFFFF));
        }
//         printf("Size read=%d\n",size);
        size=dati.size();
//         printf("Size eff=%d\n",size);
//         getchar();
    }
    else{
        dati.reserve(size);
        for(int i=0;i<size;i++){
            temp=read_short(iss);
            dati.push_back(temp);
        }
    }
}

uint8_t garf_algo::get_algo_id() const{
    return algo_id;
}

size_t garf_algo::get_size() const{
    return size;
}

size_t garf_algo::get_offset() const{
    return algo_offset;
}

uint16_t garf_algo::operator[](int index) const{
    if(index<0) return 0;
    if(index>=size) return 0;
    return dati[index];
}

void garf_algo::print() const{
    printf("* *\n* *** ALG %d Data[%d]= { ",algo_id,size);
    for(int i=0;i<size;i++) printf("%4.4x, ",dati[i]);
    printf("}\n");
}

std::vector<uint16_t> garf_algo::get_data() const{
    return dati;
}
