#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <ctime>

using namespace std;

struct Contact {
    string name;
    string category;
    string birthday;
    string phoneNumber;
    string email;
    string address;
    bool deleted = false;
};

struct IndexByNameContact {
    int index;
    string key;
};

struct IndexByAgeContact {
    int index;
    int key;
};

int calculateAge(string& birthDate) {
    int day, month, year;

    if (birthDate.size() == 8) {
        day = stoi(birthDate.substr(0, 2));
        month = stoi(birthDate.substr(3, 2));
        year = stoi(birthDate.substr(6, 2));
        if (year <= 30) year += 2000;
        else year += 1900;
    }
    else {
        cout << "\nневерный формат\n";
        return -1;
    }

    time_t t = time(nullptr);
    tm now = {};
    localtime_s(&now, &t);

    int currentYear = now.tm_year + 1900;
    int currentMonth = now.tm_mon + 1;
    int currentDay = now.tm_mday;

    int age = currentYear - year;

    if (currentMonth < month || (currentMonth == month && currentDay < day)) {
        age--;
    }

    return age;
}

string printContact(Contact c) {
    return "\nИмя: " + c.name + "\n" +
        "Категория: " + c.category + "\n" +
        "Дата рождения: " + c.birthday + "\n" +
        "Телефон: " + c.phoneNumber + "\n" +
        "E-mail: " + c.email + "\n" +
        "Адрес: " + c.address + "\n\n";
}

string printContactByName(IndexByNameContact c) {
    return "\nНомер: " + to_string(c.index) + "\nИмя: " + c.key + "\n\n";
}

string printContactByAge(IndexByAgeContact c) {
    return "\nНомер: " + to_string(c.index) + "\nВозраст: " + to_string(c.key) + "\n\n";
}

void setContact(Contact& c, int number) {
    cout << "Введите имя для " << number + 1 << " участника:\n";
    cin >> c.name;
    cout << "Введите категорию:\n";
    cin >> c.category;
    cout << "Введите дату рождения (дд.мм.гг):\n";
    cin >> c.birthday;
    cout << "Введите телефон:\n";
    cin >> c.phoneNumber;
    cout << "Введите email:\n";
    cin >> c.email;
    cout << "Введите адрес:\n";
    cin >> c.address;
}

void inputContacts(Contact* book, int size) {
    for (int i = 0; i < size; i++) {
        cout << "Контакт №" << i + 1 << endl;
        setContact(book[i], i);
    }
}

void setContactsIndexByName(IndexByNameContact*& indexBook, Contact* book, int size) {
    delete[] indexBook;
    indexBook = new IndexByNameContact[size];

    for (int i = 0; i < size; i++) {
        indexBook[i].index = i;
        indexBook[i].key = book[i].name;
    }

    cout << "\nИндекс массив по именам создан.\n";
}

void setContactsIndexByAge(IndexByAgeContact*& indexBook, Contact* book, int size) {
    delete[] indexBook;
    indexBook = new IndexByAgeContact[size];

    for (int i = 0; i < size; i++) {
        indexBook[i].index = i;
        indexBook[i].key = calculateAge(book[i].birthday);
    }

    cout << "\nИндекс массив по возрасту создан.\n";
}

void printContacts(Contact* book, int size) {
    cout << "\nСПИСОК КОНТАКТОВ\n";
    for (int i = 0; i < size; i++)
        cout << printContact(book[i]);
}

void printContactsByName(IndexByNameContact* NameBook, int size) {
    cout << "\nСПИСОК КОНТАКТОВ ПО ИМЕНИ \n";
    for (int i = 0; i < size; i++)
        cout << printContactByName(NameBook[i]);
}

void printContactsByAge(IndexByAgeContact* AgeBook, int size) {
    cout << "\nСПИСОК КОНТАКТОВ ПО ВОЗРАСТУ \n";
    for (int i = 0; i < size; i++)
        cout << printContactByAge(AgeBook[i]);
}

void saveContactsToFile(Contact* book, int size) {
    ofstream file("ContactsBook.txt");

    if (!file.is_open()) {
        cout << "Ошибка: не удалось создать файл\n";
        return;
    }

    for (int i = 0; i < size; i++) {
        Contact c = book[i];
        file << c.name << ";" << c.category << ";" << c.birthday << ";" << c.phoneNumber << ";"
            << c.email << ";" << c.address << ";\n";
    }

    file.close();
    cout << "Контакты успешно записаны в файл ContactsBook.txt\n";
}

void appendContactsToFile(Contact* book, int size) {
    ofstream file("ContactsBook.txt", ios::app);

    if (!file.is_open()) {
        cout << "Ошибка: не удалось открыть файл для дозаписи!\n";
        return;
    }

    for (int i = 0; i < size; i++) {
        Contact c = book[i];
        file << c.name << ";" << c.category << ";" << c.birthday << ";" << c.phoneNumber << ";"
            << c.email << ";" << c.address << ";\n";
    }

    file.close();
    cout << "Новые контакты успешно добавлены в файл ContactsBook.txt\n";
}

int loadContactsFromFile(Contact*& book) {
    ifstream file("ContactsBook.txt");

    if (!file.is_open()) {
        cout << "Ошибка: не удалось открыть файл для чтения!\n";
        return 0;
    }

    string line;
    int count = 0;

    while (getline(file, line)) count++;

    file.clear();
    file.seekg(0);

    book = new Contact[count];

    int i = 0;
    while (getline(file, line)) {
        stringstream ss(line);

        getline(ss, book[i].name, ';');
        getline(ss, book[i].category, ';');
        getline(ss, book[i].birthday, ';');
        getline(ss, book[i].phoneNumber, ';');
        getline(ss, book[i].email, ';');
        getline(ss, book[i].address, ';');

        i++;
    }

    file.close();
    cout << "Загружено " << count << " контактов из файла.\n";

    return count;
}

IndexByNameContact* sortByNameKey(IndexByNameContact* book, int n) {
    IndexByNameContact* sorted = new IndexByNameContact[n];

    for (int i = 0; i < n; i++)
        sorted[i] = book[i];

    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (sorted[j].key > sorted[j + 1].key)
                swap(sorted[j], sorted[j + 1]);

    return sorted;
}

IndexByNameContact* sortByNameKeyReverse(const IndexByNameContact* book, int n) {
    IndexByNameContact* sorted = new IndexByNameContact[n];

    for (int i = 0; i < n; i++)
        sorted[i] = book[i];

    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (sorted[j].key < sorted[j + 1].key)
                swap(sorted[j], sorted[j + 1]);

    return sorted;
}

IndexByAgeContact* sortByAgeKey(const IndexByAgeContact* book, int n) {
    IndexByAgeContact* sorted = new IndexByAgeContact[n];

    for (int i = 0; i < n; i++)
        sorted[i] = book[i];

    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (sorted[j].key > sorted[j + 1].key)
                swap(sorted[j], sorted[j + 1]);

    return sorted;
}

IndexByAgeContact* sortByAgeKeyReverse(const IndexByAgeContact* book, int n) {
    IndexByAgeContact* sorted = new IndexByAgeContact[n];

    for (int i = 0; i < n; i++)
        sorted[i] = book[i];

    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (sorted[j].key < sorted[j + 1].key)
                swap(sorted[j], sorted[j + 1]);

    return sorted;
}

void binarySearchByAgeIter(Contact* book, IndexByAgeContact* namebook, int n) {
    int left = 0, right = n - 1;
    int key;
    cout << "\nВведите возраст\n";
    cin >> key;

    bool found = false;

    while (left <= right) {
        int mid = left + (right - left) / 2;

        if (namebook[mid].key == key) {
            cout << "\nНайден:\n" << printContact(book[namebook[mid].index]);
            found = true;
            break;
        }
        else if (key < namebook[mid].key) right = mid - 1;
        else left = mid + 1;
    }

    if (!found) cout << "\nДанные не найдены\n";
}

bool binarySearchByNameRec(Contact* book, IndexByNameContact* namebook, int left, int right, string key) {
    if (left > right) {
        cout << "\nДанные не найдены\n";
        return false;
    }

    int mid = left + (right - left) / 2;

    if (namebook[mid].key == key) {
        cout << "\nНайден:\n" << printContact(book[namebook[mid].index]);
        return true;
    }
    else if (key < namebook[mid].key)
        return binarySearchByNameRec(book, namebook, left, mid - 1, key);
    else
        return binarySearchByNameRec(book, namebook, mid + 1, right, key);
}

void editContact(Contact* book, int n) {
    printContacts(book, n);

    int index;
    cout << "\nВведите номер записи:\n";
    cin >> index;
    index--;

    if (index < 0 || index >= n) {
        cout << "Ошибка\n";
        return;
    }

    Contact& c = book[index];

    int choice;
    do {
        cout << "\nРедактирование #" << index + 1 << "\n";
        cout << "1. ФИО\n2. Категория\n3. Дата рождения\n4. Телефон\n5. Email\n6. Адрес\n0. Выход\n";
        cin >> choice;

        switch (choice) {
        case 1: cin >> c.name; break;
        case 2: cin >> c.category; break;
        case 3: cin >> c.birthday; break;
        case 4: cin >> c.phoneNumber; break;
        case 5: cin >> c.email; break;
        case 6: cin >> c.address; break;
        }
    } while (choice != 0);
}

void markDeleteByName(Contact* book, int n) {
    printContacts(book, n);
    string key;
    cin >> key;

    bool found = false;

    for (int i = 0; i < n; i++) {
        if (book[i].name == key && !book[i].deleted) {
            book[i].deleted = true;
            found = true;
            cout << "Помечено\n";
        }
    }

    if (!found) cout << "Не найдено\n";
}

void deleteContact(Contact*& book, int& n) {
    int alive = 0;
    for (int i = 0; i < n; i++)
        if (!book[i].deleted) alive++;

    if (alive == n) {
        cout << "Нет удалённых записей\n";
        return;
    }

    Contact* newBook = new Contact[alive];

    int pos = 0;
    for (int i = 0; i < n; i++)
        if (!book[i].deleted)
            newBook[pos++] = book[i];

    delete[] book;
    book = newBook;
    n = alive;

    cout << "Удалено. Новый размер: " << n << "\n";
}

int main() {
    setlocale(LC_ALL, "ru");

    Contact* book = nullptr;
    int n = 0;

    IndexByNameContact* indexByName = nullptr;
    IndexByAgeContact* indexByAge = nullptr;

    int choice;

    do {
        cout << "\n ДЕЙСТВИЯ \n";
        cout << "1. Ввести контакты вручную\n";
        cout << "2. Показать все контакты\n";
        cout << "3. Сохранить контакты в файл\n";
        cout << "4. Дозаписать контакты в файл\n";
        cout << "5. Загрузить контакты из файла\n";
        cout << "6. Построить индекс по имени\n";
        cout << "7. Построить индекс по возрасту\n";
        cout << "8. Показать индексы по имени\n";
        cout << "9. Показать индексы по возрасту\n";
        cout << "10. Сортировать индекс по имени (А - Я)\n";
        cout << "11. Сортировать индекс по имени (Я - А)\n";
        cout << "12. Поиск по имени\n";
        cout << "13. Поиск по возрасту\n";
        cout << "14. Редактировать запись\n";
        cout << "15. Пометить запись как удалённую\n";
        cout << "16. Удалить помеченные записи\n";
        cout << "17. Сортировать возраст (младшие - старшие)\n";
        cout << "18. Сортировать возраст (старшие - младшие)\n";
        cout << "0. Выход\n";
        cin >> choice;

        switch (choice) {

        case 1:
            cout << "Сколько контактов ввести? ";
            cin >> n;
            delete[] book;
            book = new Contact[n];
            inputContacts(book, n);
            break;

        case 2:
            if (book) printContacts(book, n);
            else cout << "Нет данных.\n";
            break;

        case 3:
            if (book) saveContactsToFile(book, n);
            break;

        case 4:
            if (book) appendContactsToFile(book, n);
            break;

        case 5:
            delete[] book;
            n = loadContactsFromFile(book);
            break;

        case 6:
            if (!book) { cout << "Нет данных.\n"; break; }
            setContactsIndexByName(indexByName, book, n);
            break;

        case 7:
            if (!book) { cout << "Нет данных.\n"; break; }
            setContactsIndexByAge(indexByAge, book, n);
            break;

        case 8:
            if (indexByName) printContactsByName(indexByName, n);
            else cout << "Индекс не создан.\n";
            break;

        case 9:
            if (indexByAge) printContactsByAge(indexByAge, n);
            else cout << "Индекс не создан.\n";
            break;

        case 10: {
            if (!indexByName) break;
            IndexByNameContact* sorted = sortByNameKey(indexByName, n);
            printContactsByName(sorted, n);
            delete[] sorted;
            break;
        }

        case 11: {
            if (!indexByName) break;
            IndexByNameContact* sorted = sortByNameKeyReverse(indexByName, n);
            printContactsByName(sorted, n);
            delete[] sorted;
            break;
        }

        case 12: {
            if (!indexByName) break;
            string key;
            cin >> key;
            binarySearchByNameRec(book, indexByName, 0, n - 1, key);
            break;
        }

        case 13:
            if (indexByAge) binarySearchByAgeIter(book, indexByAge, n);
            break;

        case 14:
            editContact(book, n);
            break;

        case 15:
            markDeleteByName(book, n);
            break;

        case 16:
            deleteContact(book, n);
            setContactsIndexByName(indexByName, book, n);
            setContactsIndexByAge(indexByAge, book, n);
            break;

        case 17: {
            if (!indexByAge) break;
            IndexByAgeContact* sorted = sortByAgeKey(indexByAge, n);
            printContactsByAge(sorted, n);
            delete[] sorted;
            break;
        }

        case 18: {
            if (!indexByAge) break;
            IndexByAgeContact* sorted = sortByAgeKeyReverse(indexByAge, n);
            printContactsByAge(sorted, n);
            delete[] sorted;
            break;
        }

        }

    } while (choice != 0);

    delete[] book;
    delete[] indexByName;
    delete[] indexByAge;

    return 0;
}
