/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ScalarConverter.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsaeed < tsaeed@student.42amman.com >      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/01 22:05:27 by tsaeed            #+#    #+#             */
/*   Updated: 2026/03/01 22:34:54 by tsaeed           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ScalarConverter.hpp"
#include <limits>
#include <sstream>
#include <iomanip>

ScalarConverter::ScalarConverter() {}

ScalarConverter::ScalarConverter(const ScalarConverter &other)
{
	(void)other;
}

ScalarConverter &ScalarConverter::operator=(const ScalarConverter &other)
{
	(void)other;
	return *this;
}

ScalarConverter::~ScalarConverter() {}

// ─── Helper: detect type ────────────────────────────────────────────────────

enum LiteralType
{
	CHAR,
	INT,
	FLOAT,
	DOUBLE,
	PSEUDO_FLOAT,
	PSEUDO_DOUBLE,
	INVALID
};

static bool isCharLiteral(const std::string &s)
{
	return (s.length() == 3 && s[0] == '\'' && s[2] == '\'');
}

static bool isIntLiteral(const std::string &s)
{
	size_t i = 0;
	if (s.empty())
		return false;
	if (s[i] == '+' || s[i] == '-')
		i++;
	if (i == s.length())
		return false;
	for (; i < s.length(); i++)
	{
		if (!std::isdigit(s[i]))
			return false;
	}
	return true;
}

static bool isFloatLiteral(const std::string &s)
{
	if (s.empty() || s[s.length() - 1] != 'f')
		return false;
	std::string base = s.substr(0, s.length() - 1);
	if (base.empty())
		return false;
	size_t i = 0;
	if (base[i] == '+' || base[i] == '-')
		i++;
	if (i == base.length())
		return false;
	bool dotFound = false;
	bool digitFound = false;
	for (; i < base.length(); i++)
	{
		if (base[i] == '.')
		{
			if (dotFound)
				return false;
			dotFound = true;
		}
		else if (std::isdigit(base[i]))
			digitFound = true;
		else
			return false;
	}
	return dotFound && digitFound;
}

static bool isDoubleLiteral(const std::string &s)
{
	if (s.empty())
		return false;
	size_t i = 0;
	if (s[i] == '+' || s[i] == '-')
		i++;
	if (i == s.length())
		return false;
	bool dotFound = false;
	bool digitFound = false;
	for (; i < s.length(); i++)
	{
		if (s[i] == '.')
		{
			if (dotFound)
				return false;
			dotFound = true;
		}
		else if (std::isdigit(s[i]))
			digitFound = true;
		else
			return false;
	}
	return dotFound && digitFound;
}

static LiteralType detectType(const std::string &s)
{
	if (s == "-inff" || s == "+inff" || s == "nanf")
		return PSEUDO_FLOAT;
	if (s == "-inf" || s == "+inf" || s == "nan")
		return PSEUDO_DOUBLE;
	if (isCharLiteral(s))
		return CHAR;
	if (isIntLiteral(s))
		return INT;
	if (isFloatLiteral(s))
		return FLOAT;
	if (isDoubleLiteral(s))
		return DOUBLE;
	return INVALID;
}

// ─── Helper: print results ──────────────────────────────────────────────────

static void printChar(double value, bool impossible)
{
	std::cout << "char: ";
	if (impossible || value != value || value < 0 || value > 127)
		std::cout << "impossible" << std::endl;
	else if (!std::isprint(static_cast<int>(value)))
		std::cout << "Non displayable" << std::endl;
	else
		std::cout << "'" << static_cast<char>(value) << "'" << std::endl;
}

static void printInt(double value, bool impossible)
{
	std::cout << "int: ";
	if (impossible || value != value
		|| value < static_cast<double>(INT_MIN)
		|| value > static_cast<double>(INT_MAX))
		std::cout << "impossible" << std::endl;
	else
		std::cout << static_cast<int>(value) << std::endl;
}

static void printFloat(double value)
{
	float f = static_cast<float>(value);
	std::ostringstream oss;
	oss << f;
	std::string s = oss.str();
	std::cout << "float: " << s;
	if (f == f && f != std::numeric_limits<float>::infinity()
		&& f != -std::numeric_limits<float>::infinity()
		&& s.find('.') == std::string::npos
		&& s.find('e') == std::string::npos)
		std::cout << ".0";
	std::cout << "f" << std::endl;
}

static void printDouble(double value)
{
	std::ostringstream oss;
	oss << value;
	std::string s = oss.str();
	std::cout << "double: " << s;
	if (value == value && value != std::numeric_limits<double>::infinity()
		&& value != -std::numeric_limits<double>::infinity()
		&& s.find('.') == std::string::npos
		&& s.find('e') == std::string::npos)
		std::cout << ".0";
	std::cout << std::endl;
}

// ─── Main convert ───────────────────────────────────────────────────────────

void ScalarConverter::convert(const std::string &literal)
{
	LiteralType type = detectType(literal);

	if (type == INVALID)
	{
		std::cout << "char: impossible" << std::endl;
		std::cout << "int: impossible" << std::endl;
		std::cout << "float: impossible" << std::endl;
		std::cout << "double: impossible" << std::endl;
		return;
	}

	double value = 0;
	bool overflow = false;

	switch (type)
	{
		case CHAR:
			value = static_cast<double>(literal[1]);
			break;
		case INT:
		{
			errno = 0;
			long l = std::strtol(literal.c_str(), NULL, 10);
			if (errno == ERANGE || l < INT_MIN || l > INT_MAX)
				overflow = true;
			value = static_cast<double>(l);
			break;
		}
		case FLOAT:
		case PSEUDO_FLOAT:
		{
			value = static_cast<double>(std::strtof(literal.c_str(), NULL));
			break;
		}
		case DOUBLE:
		case PSEUDO_DOUBLE:
		{
			value = std::strtod(literal.c_str(), NULL);
			break;
		}
		default:
			break;
	}

	printChar(value, overflow);
	printInt(value, overflow);
	printFloat(value);
	printDouble(value);
}
