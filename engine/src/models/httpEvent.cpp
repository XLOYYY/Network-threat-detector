#include "httpEvent.h"
#include <iostream>

int main() {

httpResponseEvent r1("Ok","Server", "Content", 555);

std::cout<<r1.getStatus()<<"\n"<<r1.getServer()<<"\n"<<r1.getBody()<<"\n"<<r1.getContentType()<<std::endl;

}

