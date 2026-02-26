/// @file
/// @brief Файл содержит объявление класса IConfigProvider
///
/// @copyright Copyright (c) 2022 Infotecs. All Rights Reserved.

#pragma once

#include <string>
#include <type_traits>
#include <unordered_map>
#include <ca_service/utils/exception.h>


namespace utils
{

namespace detail
{

std::string ConfigParamInvalid( const std::string& message, const std::string& paramName, const std::string& paramValue );

std::string ConfigParamNotFound( const std::string& paramName );

std::string ConfigParamOutOfRange( const std::string& paramName, const std::string& paramValue,
     const std::string& minValue, const std::string& maxValue );

} //namespace detail


using ConfigParamValue = std::optional< std::string >;


/// @brief Интерфейс доступа к конфигурационным параметрам
class IConfigProvider
{
public:
     /// @brief Деструктор
     virtual ~IConfigProvider() = default;

     /// @brief Проверить наличие параметра
     /// @param name Имя параметра
     /// @return Результат проверки
     virtual bool Has( const std::string& name ) const = 0;

     /// @brief Получить значение строкового параметра
     /// @tparam T Тип значения
     /// @param name Имя параметра
     /// @return Значение параметра
     template< typename T >
     std::enable_if_t< std::is_same<std::string, T>::value, const T > Get( const std::string& name ) const
     {
          return TryGetValue( name );
     }

     /// @brief Получить значение знакового целочисленного параметра
     /// @tparam T Тип значения
     /// @param name Имя параметра
     /// @return Значение параметра
     template< typename T >
     std::enable_if_t< std::is_integral<T>::value && std::is_signed<T>::value, const T > Get( const std::string& name,
              const T& minValue = std::numeric_limits< T >::min(), const T& maxValue = std::numeric_limits< T >::max()) const
     {
          const auto& v = TryGetValue( name );

          T i{};
          try
          {
               i = static_cast<T>(std::stoll( v ));
          }
          catch( const std::exception& )
          {
               throw Exception( Error::InvalidParameter ) << detail::ConfigParamInvalid( "Недопустимое преобразование типа", name, v );
          }

          if ( i < minValue || i > maxValue)
          {
               throw Exception( Error::InvalidParameter ) << detail::ConfigParamOutOfRange( name, v, std::to_string( minValue ), std::to_string( maxValue ) );
          }

          return i;
     }

     /// @brief Получить значение беззнакового целочисленного параметра
     /// @tparam T Тип значения
     /// @param name Имя параметра
     /// @return Значение параметра
     template< typename T >
     std::enable_if_t< std::is_integral<T>::value && std::is_unsigned<T>::value, const T > Get( const std::string& name,
            const T& minValue = std::numeric_limits< T >::min(), const T& maxValue = std::numeric_limits< T >::max()) const
     {
          const auto& v = TryGetValue( name );

          T i{};
          try
          {
               i = std::stoull( v );
          }
          catch( const std::exception& )
          {
               throw Exception( Error::InvalidParameter ) << detail::ConfigParamInvalid( "Недопустимое преобразование типа", name, v );
          }

         if ( i < minValue || i > maxValue)
         {
             throw Exception( Error::InvalidParameter ) << detail::ConfigParamOutOfRange( name, v, std::to_string( minValue ), std::to_string( maxValue ) );
         }

         return i;
     }

     /// @brief Получить нативное значение из контейнера параметров
     /// @param name Имя параметра
     /// @return Значение параметра
     virtual std::string GetValue( const std::string& name ) const = 0;

protected:

     /// @brief Попробовать получить нативное значение из контейнера параметров
     /// @param name Имя параметра
     /// @return Значение параметра
     std::string TryGetValue( const std::string& name ) const
     {
          try
          {
               return GetValue( name );
          }
          catch( const std::exception& )
          {
               throw Exception( Error::NotFound ) << detail::ConfigParamNotFound( name );
          }
     }
};

} //namespace utils
