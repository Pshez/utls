
#pragma once

#include <ca_service/utils/exception.h>
#include <ca_service/utils/logger.h>

#define GTEST_CATCH_EXCEPTIONS \
catch( ... ) \
{ \
     FAIL() << ::utils::ExceptionStackToString( ::utils::DefaultExceptionStackReader.GetCurrentStack() ); \
}

#define ENV_VAR_PKCS11_MODULE "PKCS11_MODULE"
#define ENV_VAR_PKCS11_MODULE_SESSION "PKCS11_MODULE_SESSION"
#define ENV_VAR_TOKEN_SLOT_ID "TOKEN_SLOT_ID"