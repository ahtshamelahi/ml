#include "server.h"

square_out *
squareproc_1_svc(square_in *inp, struct svc_req *rqstp )
{
    static square_out out;
    out.res1 = inp->arg1 * inp->arg1;
    return (&out);
}



// L6 named pipe: dofifoparent.c

// L9 rpc square_server.c

// L10 myheader.h