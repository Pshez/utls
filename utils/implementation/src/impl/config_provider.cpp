/// @file
/// @brief Файл содержит реализацию класса IConfigProvider
///
/// @copyright Copyright 2022 InfoTeCS.

#include <ca_service/utils/interfaces/i_config_provider.h>

#include <fmt/format.h>


namespace utils::detail
{

std::string ConfigParamInvalid( const std::string& message, const std::string& paramName, const std::string& paramValue )
{
     return fmt::format("Недопустимый конфигурационный параметр (\"{}\" = \"{}\"). {}.", paramName, paramValue, message);
}

std::string ConfigParamNotFound( const std::string& paramName )
{
     return fmt::format( "Конфигурационный параметр \"{}\" не найден", paramName );
}

std::string ConfigParamOutOfRange( const std::string& paramName, const std::string& paramValue,
     const std::string& minValue, const std::string& maxValue )
{
     return fmt::format( "Значение конфигурационного параметра выходит за границу диапазона допустимых значений (\"{}\" = \"{}\"). Значение должно соответствовать: v >= {} and v <= {}",
          paramName, paramValue, minValue, maxValue );
}

} //namespace utils::detail