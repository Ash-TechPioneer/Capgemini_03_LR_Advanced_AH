#ifndef _GLOBALS_H
#define _GLOBALS_H

//--------------------------------------------------------------------
// Include Files
#include "lrun.h"
#include "web_api.h"
#include "lrw_custom_body.h"

//--------------------------------------------------------------------
// Error Handling Function
void check_response_error(char *transaction_name) {
    int status = web_get_int_property(HTTP_INFO_RETURN_CODE);
    
    if (status == 404) {
        lr_error_message("ERROR: 404 Not Found in transaction: %s", 
                        transaction_name);
        lr_set_transaction_status(LR_FAIL);
    }
    else if (status == 500) {
        lr_error_message("ERROR: 500 Server Error in transaction: %s", 
                        transaction_name);
        lr_set_transaction_status(LR_FAIL);
    }
    else if (status == 200) {
        lr_log_message("OK: %s returned HTTP 200", transaction_name);
    }
}

#endif // _GLOBALS_H