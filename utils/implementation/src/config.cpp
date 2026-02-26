/// @file
/// @brief Вспомогательные функции для работы с параметрами конфигурации
///
/// @copyright Copyright 2023 InfoTeCS.

#include <ca_service/utils/config.h>


namespace utils
{

void GetConfigValue( const ConfigParamValue& rawValue, bool& value )
{
     if( !rawValue.has_value() )
     {
          throw Exception( Error::NotFound ) << "Отсутствует значение параметра конфигурационного файла";
     }

     if( rawValue.value() == "false" )
     {
          value = false;
     }
     else if( rawValue.value() == "true" )
     {
          value = true;
     }
     else
     {
          throw Exception( Error::InvalidParameter ) << "Не удалось преобразовать логическое значение конфигурационного файла";
     }
}

void GetConfigValue( const ConfigParamValue& rawValue, std::string& value )
{
     if( !rawValue.has_value() )
     {
          throw Exception( Error::NotFound ) << "Отсутствует значение параметра конфигурационного файла";
     }

     value = rawValue.value();
}

void GetConfigValue( const ConfigParamValue& rawValue, std::int64_t& value )
{
     if( !rawValue.has_value() )
     {
          throw Exception( Error::NotFound ) << "Отсутствует значение параметра конфигурационного файла";
     }

     value = std::stoll( rawValue.value() );
}

} //namespace utils
