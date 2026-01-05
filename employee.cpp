#include <cstdlib>
#include <ctime>

#include "employee.h"

int id_counter = 0;


Employee* make_emp(std::string name, std::string surname, long pesel, long phone_num, Address* address) {
	Employee* new_emp = new Employee;

	new_emp->id = id_counter;
	id_counter++;

	new_emp->name = name;
	new_emp->surname = surname;
	new_emp->pesel = pesel;
	new_emp->phone_num = phone_num;
	new_emp->address = address;

	return new_emp;
}


Address* make_adr(std::string street, int house_num, std::string city, int post_code) {
	Address* new_adr = new Address;

	new_adr->street = street;
	new_adr->house_num = house_num;
	new_adr->city = city;
	new_adr->post_code = post_code;

	return new_adr;
}
