#pragma once

#include <type_traits>
#include <vector>
#include <list>
#include <array>
#include <tuple>
#include <string>
#include <cstddef> // (тут std::size_t)

/*
 структуры, с помощью которых можно понять подходит ли наш контейнер в пул разрешенных:
 std::vector<int>, std::array<int>, std::tuple<int, ...>, std::string
*/

template<typename Container, typename enable = void>
struct is_valid_container : std::false_type {};

// специализация для целочисленного типа
template<typename Int>
struct is_valid_container<
    Int, std::enable_if_t<std::is_integral_v<Int>>
> : std:: true_type {};

// специализация для вектора
template<typename T>
struct is_valid_container<std::vector<T>> : std::is_integral<T> {};

// специализация для массива
template<typename T, std::size_t N>
struct is_valid_container<std::array<T, N>> : std::is_integral<T> {};

// специализация для связанного списка
template<typename T>
struct is_valid_container<std::list<T>> : std::is_integral<T> {};

// специализация для тюпла
template<typename T, typename ...Args>
struct is_valid_container<std::tuple<T, Args...>> : std::bool_constant <
    std::is_integral_v<T> and (std::is_same_v<T, Args> and ...)
> {};

// специализация для std::string
template<>
struct is_valid_container<std::string> : std::true_type {};

template<typename Container>
inline constexpr bool is_valid_container_v = is_valid_container<Container>::value;
