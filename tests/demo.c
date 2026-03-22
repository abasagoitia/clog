//
// Created by everythingnice on 8/26/24.
//

#include "clog.h"

int main(void) {
    clog(DBG, "Hello World\n");
    clog(TRACE, "RHello World\n");
    clog(INFO, "Hello World\n");
    clog(WARN, "Hello World\n");
    clog(EMERG, "Hello World\n");
}

