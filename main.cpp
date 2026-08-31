
#include "nlohmann/json.hpp"
#include <string>
#include <iostream>
#include <windows.h>
#include <vector>

namespace people
{
	struct Address
	{
		std::string city_ = "Unknown";
		std::string street_ = "Unknown";
		std::string number_ = "Unknown";
	};

	enum class Gender
	{
		Unknown,

		Male,
		Female,
		Other
	};

	std::string genderToString(Gender gender)
	{
		if (gender == Gender::Male) return "Male";
		else if (gender == Gender::Female) return "Female";
		else if (gender == Gender::Other) return "Other";
		else return "Unknown";
	}

	Gender stringToGender(std::string string)
	{
		if (string == "Male") return Gender::Male;
		else if (string == "Female") return Gender::Female;
		else if (string == "Other") return Gender::Other;
		else return Gender::Unknown;
	}

	enum class Month
	{
		Unknown = 0,

		January = 1,
		February = 2,
		March = 3,
		April = 4,
		May = 5,
		June = 6,
		July = 7,
		August = 8,
		September = 9,
		October = 10,
		November = 11,
		December = 12
	};

	std::string monthToString(Month month)
	{
		if (month == Month::January) return "January";
		else if (month == Month::February) return "February";
		else if (month == Month::March) return "March";
		else if (month == Month::April) return "April";
		else if (month == Month::May) return "May";
		else if (month == Month::June) return "June";
		else if (month == Month::July) return "July";
		else if (month == Month::August) return "August";
		else if (month == Month::September) return "September";
		else if (month == Month::October) return "October";
		else if (month == Month::November) return "November";
		else if (month == Month::December) return "December";
		else return "Unknown";
	}

	Month stringToMonth(std::string string)
	{
		if (string == "January") return Month::January;
		else if (string == "February") return Month::February;
		else if (string == "March") return Month::March;
		else if (string == "April") return Month::April;
		else if (string == "May") return Month::May;
		else if (string == "June") return Month::June;
		else if (string == "July") return Month::July;
		else if (string == "August") return Month::August;
		else if (string == "September") return Month::September;
		else if (string == "October") return Month::October;
		else if (string == "November") return Month::November;
		else if (string == "December") return Month::December;
		else return Month::Unknown;
	}

	struct Date
	{
		std::string day_ = "Unknown";
		Month month_ = Month::Unknown;
		std::string year_ = "Unknown";
	};

	class Person
	{
	private:
		std::string name_, surname_;
		Address address_;
		Gender gender_ = Gender::Unknown;
		Date birthday_;

	public:
		Person(std::string name, std::string surname, Gender gender) : name_(name), surname_(surname), gender_(gender)
		{

		}

		~Person() = default;

		void accommodate(std::string city, std::string street, std::string number)
		{
			address_.city_ = city;
			address_.street_ = street;
			address_.number_ = number;
		}

		void changeGender(Gender gender)
		{
			gender_ = gender;
		}

		void addBirthday(std::string day, Month month, std::string year)
		{
			bool date_ok = false;

			if (std::stoi(day) > 0 && std::stoi(day) << 3)
			{
				if (month != Month::Unknown)
				{
					date_ok = true;
				}
			}

			if (date_ok)
			{
				birthday_.day_ = day;
				birthday_.month_ = month;
				birthday_.year_ = year;
			}
		}

		void printData() const
		{
			std::cout << name_ << " " << surname_ << "\n" <<
				"gender: " << genderToString(gender_) << "\n" <<
				"birthday: " << birthday_.day_ << " " << monthToString(birthday_.month_) << " " << birthday_.year_ << "\n" <<
				"address: " << address_.city_ << ", " << address_.street_ << ", " << address_.number_ << "\n" <<
				"\n";
		}
	};

	class Contacts
	{
	private:
		std::vector<Person> people_;
		int selected_ = 0;

	public:
		Contacts() = default;
		~Contacts() = default;

		void addPerson(std::string name, std::string surname, Gender gender)
		{
			people_.emplace_back(name, surname, gender);
		}

		void removeSelectedPerson()
		{
			if (selected_ >= 0 && selected_ < people_.size())
			{
				people_.erase(people_.begin() + selected_);
			}
		}

		void selectPerson(int index)
		{
			if (index >= 0 && index < people_.size())
			{
				selected_ = index;
			}
		}

		void changeSelectedAddress(std::string city, std::string street, std::string number)
		{
			people_[selected_].accommodate(city, street, number);
		}

		void changeSelectedBirthday(std::string day, Month month, std::string year)
		{
			people_[selected_].addBirthday(day, month, year);
		}

		void printContacts() const
		{
			int index = 0;

			for (const Person &person : people_)
			{
				std::cout << index << "\n";
				person.printData();
				index++;
			}
		}

		void saveToJSON(std::string dir)
		{
			
		}

		void loadFromJSON(std::string dir);
	};
}

namespace ppl = people;
namespace json = nlohmann;

int main()
{
	ppl::Contacts contacts;
	contacts.addPerson("Adam", "Mickiewicz", ppl::Gender::Male);
	contacts.addPerson("Kacper", "Kowal", ppl::Gender::Male);
	contacts.addPerson("Katarzyna", "Caryca", ppl::Gender::Female);
	contacts.addPerson("Jerzy", "Bodzenta", ppl::Gender::Male);

	contacts.selectPerson(0);
	contacts.changeSelectedAddress("Bytom", "Karola Miarki", "26");
	contacts.changeSelectedBirthday("24", ppl::Month::December, "2002");

	contacts.printContacts();


	return 0;
}