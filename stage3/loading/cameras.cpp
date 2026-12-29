#include "cameras.h"

namespace idas3 {

const std::int32_t* read_shots(const std::int32_t* file,CameraFile& out){
    const int count=*file++;
    for(int i=0;i<count;++i){
        const int bytes=*file++;
        out.camera(static_cast<CameraKind>(file[0]),file);
        file+=bytes/4;                                      // an unknown kind can be skipped, because the length is there
    }
    return file;
}

void read_trackside_file(const std::int32_t* file,CameraFile& out){
    const int count=*file;
    file=read_shots(file,out);
    for(int i=0;i<count;++i,file+=2)out.stretch(*reinterpret_cast<const Stretch*>(file));
}

int camera_file(int course,int direction){
    if(course==kEndingCameras&&direction==0)return 18;
    const auto known=[](int n,int last){return n<0||n>last?0:n;};
    return known(course,8)*2+known(direction,1);
}
}   // namespace idas3
