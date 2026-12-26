#pragma once
#include <string>
#include <ctime>
#include "core/AppRole.h"

using namespace std;

class User {
private:
    string email;
    string passwordHash;
    string fullName;
    string birthDate;
    string phone;
    time_t registeredAt;
    AppRole role;
    string department;
    string location;
    string legacyStatus;
public:
    User();
    User(const string& email, 
         const string& passwordHash,
         const string& fullName,
         const string& birthDate,
         const string& phone,
         time_t registeredAt,
         AppRole role = AppRole::Customer);

    string getEmail() const;
    string getPasswordHash() const;
    string getFullName() const;
    string getBirthDate() const;
    string getPhone() const;
    time_t getRegisteredAt() const;
    AppRole getRole() const;
    string getUsername() const;
    const string& getDepartment() const { return department; }
    const string& getLocation() const { return location; }
    const string& getLegacyStatus() const { return legacyStatus; }
    void setDepartment(const string& value) { department = value; }
    void setLocation(const string& value) { location = value; }
    void setLegacyStatus(const string& value) { legacyStatus = value; }

    void setPasswordHash(const string&);
    void setFullName(const string&);
    void setBirthDate(const string&);
    void setPhone(const string&);
    void setRole(AppRole);

    string getRoleString() const;
    static AppRole parseRole(const string& roleStr);
};
