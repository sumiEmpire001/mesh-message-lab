#include <cassert>
#include <cstdint>
#include "mesh_frame.hpp"
int main(){mesh::Frame f;f.sender=42;f.sequence=65535;f.type=3;f.length=3;f.payload[0]=1;f.payload[1]=2;f.payload[2]=255;
 std::uint8_t b[128]={0};std::size_t n=0;assert(mesh::encode(f,b,sizeof(b),n)&&n==13);
 mesh::Frame g;assert(mesh::decode(b,n,g));assert(g.sender==42&&g.sequence==65535&&g.length==3&&g.payload[2]==255);
 b[9]^=1;assert(!mesh::decode(b,n,g));assert(!mesh::encode(f,b,12,n));mesh::Frame bad;bad.length=97;assert(!mesh::encode(bad,b,sizeof(b),n));assert(!mesh::decode(b,9,g));}
