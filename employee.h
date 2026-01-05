#ifndef _LAB_10_PROJECT_EMPLOYEE_
#define _LAB_10_PROJECT_EMPLOYEE_

#include <string>

struct Employee;
struct Address;

struct Employee {
	long id;
	std::string name;
	std::string surname;
	long pesel;
	long phone_num;
	Address* address;
	std::string job = std::string();
	int salary = 0;
};
typedef Employee Emp;

struct Address {
	std::string street;
	int house_num;
	std::string city;
	int post_code;
};

Employee* make_emp(std::string name, std::string surname, long pesel, long phone_num, Address* address);
Address* make_adr(std::string street, int house_num, std::string city, int post_code);

#endif