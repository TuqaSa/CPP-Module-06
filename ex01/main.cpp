/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsaeed < tsaeed@student.42amman.com >      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/01 22:10:00 by tsaeed            #+#    #+#             */
/*   Updated: 2026/03/01 22:36:13 by tsaeed           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include "Serializer.hpp"

int main(void)
{
	Data original;
	original.id = 42;
	original.name = "Amman";

	std::cout << "=== Original Data ===" << std::endl;
	std::cout << "Address : " << &original << std::endl;
	std::cout << "id      : " << original.id << std::endl;
	std::cout << "name    : " << original.name << std::endl;

	uintptr_t raw = Serializer::serialize(&original);
	std::cout << "\n=== Serialized ===" << std::endl;
	std::cout << "Raw uintptr_t value: " << raw << std::endl;

	Data *result = Serializer::deserialize(raw);
	std::cout << "\n=== Deserialized ===" << std::endl;
	std::cout << "Address : " << result << std::endl;
	std::cout << "id      : " << result->id << std::endl;
	std::cout << "name    : " << result->name << std::endl;

	std::cout << "\n=== Verification ===" << std::endl;
	if (result == &original)
		std::cout << "SUCCESS: deserialized pointer == original pointer" << std::endl;
	else
		std::cout << "FAILURE: pointers do not match" << std::endl;

	return 0;
}
