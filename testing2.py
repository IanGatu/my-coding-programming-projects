class Student:
    def __init__(self, name, password):
        self.name = name                 # Public
        self._grades = []                # Protected (initialized here!)
        self.__password = password       # Private

    def display_info(self):
        return f"Name: {self.name}"

    def add_grade(self, grade):
        self._grades.append(grade)

    def get_average(self, password):
        if password == self.__password:
            if self._grades:
                return sum(self._grades) / len(self._grades)
            else:
                return "No grades available."
        else:
            return "Access denied: Incorrect password"
    
    def change_password(self, old_password, new_password):
        if old_password == self.__password:
            self.__password = new_password
            return "Password changed successfully"
        else:
            return "Error: Incorrect old password"


# Test
s1 = Student("Alice", "myPassword")

print(s1.name)   # Public ✅
print(s1.display_info())  # Public method ✅

s1.add_grade(85)
s1.add_grade(90)

print(s1._grades)     # ⚠️ Works, but not recommended
print(s1.get_average("myPassword"))  # 87.5 ✅
print(s1.get_average("wrong"))       # "Access denied: Incorrect password"

print(s1.change_password("myPassword", "newPass")) 
print(s1.get_average("newPass"))     # 87.5 ✅
