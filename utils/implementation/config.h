/// @file
/// @brief Вспомогательные функции для работы с параметрами конфигурации
///
/// @copyright Copyright 2023 InfoTeCS.

#pragma once

#include <ca_service/utils/interfaces/i_config_provider.h>


namespace utils
{

/// @brief Преобразование значение конфигурационного параметра
/// @param rawValue Исходное значение
/// @param value Преобразованное значение
void GetConfigValue( const ConfigParamValue& rawValue, bool& value );
void GetConfigValue( const ConfigParamValue& rawValue, std::string& value );
void GetConfigValue( const ConfigParamValue& rawValue, std::int64_t& value );

/// @brief Преобразование значение конфигурационного параметра
/// @tparam T Тип значения
/// @param rawValue Исходное значение
/// @return Значение
template< class T >
T GetConfigValue( const ConfigParamValue& rawValue )
{
     T value;
     GetConfigValue( rawValue, value );
     return value;
}

} //namespace utils
