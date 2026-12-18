#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
namespace mesh {
static const std::size_t kMaxPayload=96;
static const std::uint8_t kVersion=1;
struct Frame { std::uint16_t sender,sequence; std::uint8_t type,length; std::array<std::uint8_t,kMaxPayload> payload;
 Frame():sender(0),sequence(0),type(0),length(0),payload(){} };
inline std::uint16_t crc16(const std::uint8_t* p,std::size_t n){
 std::uint16_t c=0xFFFF;for(std::size_t i=0;i<n;++i){c^=static_cast<std::uint16_t>(p[i])<<8;
 for(int b=0;b<8;++b)c=(c&0x8000)?static_cast<std::uint16_t>((c<<1)^0x1021):static_cast<std::uint16_t>(c<<1);}return c;}
inline bool encode(const Frame& f,std::uint8_t* out,std::size_t cap,std::size_t& written){
 written=0;if(!out||f.length>kMaxPayload||cap<10u+f.length)return false;
 out[0]=0x4D;out[1]=kVersion;out[2]=static_cast<std::uint8_t>(f.sender>>8);out[3]=static_cast<std::uint8_t>(f.sender);
 out[4]=static_cast<std::uint8_t>(f.sequence>>8);out[5]=static_cast<std::uint8_t>(f.sequence);out[6]=f.type;out[7]=f.length;
 for(std::size_t i=0;i<f.length;++i)out[8+i]=f.payload[i];
 const std::uint16_t c=crc16(out,8u+f.length);out[8u+f.length]=static_cast<std::uint8_t>(c>>8);out[9u+f.length]=static_cast<std::uint8_t>(c);
 written=10u+f.length;return true;}
inline bool decode(const std::uint8_t* in,std::size_t n,Frame& f){
 if(!in||n<10||in[0]!=0x4D||in[1]!=kVersion||in[7]>kMaxPayload||n!=10u+in[7])return false;
 const std::uint16_t e=crc16(in,n-2),a=static_cast<std::uint16_t>((static_cast<std::uint16_t>(in[n-2])<<8)|in[n-1]);if(e!=a)return false;
 Frame t;t.sender=static_cast<std::uint16_t>((in[2]<<8)|in[3]);t.sequence=static_cast<std::uint16_t>((in[4]<<8)|in[5]);t.type=in[6];t.length=in[7];
 for(std::size_t i=0;i<t.length;++i)t.payload[i]=in[8+i];f=t;return true;}
}
