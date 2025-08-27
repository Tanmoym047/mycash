#include <bits/stdc++.h>
#include <conio.h>
using namespace std;

ifstream hin("history.txt");
ofstream hout("history.txt", std::ios::app);
ifstream memin("member.txt");
ofstream memout("member.txt", std::ios::app);

void showHistory()
{
    ifstream hin1("history.txt");
    string temp;
    while (hin1.eof() != true)
    {
        getline(hin1, temp);
        cout << temp << endl;
    }
    hin1.close();
}
string pass_gen()
{
    string p = "";
    char ch;
    ch = getch();
    while (ch != 13)
    {
        p.push_back(ch);
        cout << "*";
        ch = getch();
    }
    cout << endl;
    return p;
}

int transID = 100;
class Member
{
public:
    string mobile_no, pin;
    int amount = 0;
    string name;
    bool exist;

    void update()
    {
        random_device rd;
        uniform_int_distribution<int> dist(1000, 9999);
        int rand = dist(rd), OTP;
        cout << "MyCash OTP: " << rand << endl;
        cout << "Enter OTP: " << endl;
        cin >> OTP;
        if (OTP != rand)
        {
            cout << "OTP does NOT matched" << endl;
            return;
        }
        if (OTP == rand)
        {
            string old_name = name;
            string new_pin, old_pin, confirm_new_pin;
            cout << "Old Name: " << old_name << endl;
            cout << "New Name: " << endl;
            fflush(stdin);
            getline(cin, name);
            cout << "Old PIN: " << endl;
            old_pin = pass_gen();
            cout << "New PIN: " << endl;
            new_pin = pass_gen();
            cout << "Confirm New PIN: " << endl;
            confirm_new_pin = pass_gen();
            if (new_pin != confirm_new_pin)
            {
                cout << "Pins must be same" << endl;
                return;
            }
            cout << "Update Successful" << endl;
            pin = new_pin;
            memout << mobile_no << "\t" << name << "\t\t" << new_pin << endl;
        }
        else
            cout << "Update Unsuccessful" << endl;
    }

    void remove()
    {
        random_device rd;
        uniform_int_distribution<int> dist(1000, 9999);
        int rand = dist(rd), OTP;
        cout << "MyCash OTP: " << rand << endl;
        cout << "Enter OTP: " << endl;
        cin >> OTP;
        if (OTP != rand)
        {
            cout << "OTP does NOT matched" << endl;
            return;
        }
        if (OTP == rand)
        {
            exist = false;
            cout << "Remove Successful" << endl;
        }
        else
            cout << "Remove Unsuccessful" << endl;
    }

    void cashIn()
    {
        int money;
        char c;
        cout << "Enter Amount: " << endl;
        cin >> money;
        cout << "Are you sure? (y/n): " << endl;
        cin >> c;
        if (c == 'y')
        {
            amount += money;
            cout << "Cash In Successful" << endl;
            transID++;
            time_t now = time(0);
            char *date_time = ctime(&now);
            hout << transID << "\t\t" << mobile_no << "\t\tCash-In\t\t\t" << money << "\t" << amount << "\t\t" << date_time << endl;
        }
        else
        {
            cout << "Cash In Unsuccessful" << endl;
        }
    }

    void cashOut()
    {
        random_device rd;
        uniform_int_distribution<int> dist(1000, 9999);
        int rand = dist(rd), OTP;
        int money;
        char c;
        cout << "Enter Amount: " << endl;
        cin >> money;
        cout << "Are you sure? (y/n): " << endl;
        cin >> c;
        cout << "MyCash OTP: " << rand << endl;
        cout << "Enter OTP: " << endl;
        cin >> OTP;
        if (OTP != rand)
        {
            cout << "OTP does NOT matched" << endl;
            return;
        }
        if (c == 'y' && amount >= money)
        {
            amount -= money;
            cout << "Cash Out Successful" << endl;
            transID++;
            time_t now = time(0);
            char *date_time = ctime(&now);
            hout << transID << "\t\t" << mobile_no << "\t\tCash-Out\t\t" << money << "\t" << amount << "\t\t" << date_time << endl;
        }
        else
        {
            cout << "Cash Out Unsuccessful" << endl;
        }
    }

    void sendMoney()
    {
        int money;
        string number;
        char c;
        cout << "Enter Destination: " << endl;
        cin >> number;
        if (number[0] != '0' or number[1] != '1' or number.length() != 11)
        {
            cout << "Destination Mobile no. is invalid" << endl;
            return;
        }
        cout << "Enter Amount: " << endl;
        cin >> money;
        cout << "Are you sure? (y/n): " << endl;
        cin >> c;
        random_device rd;
        uniform_int_distribution<int> dist(1000, 9999);
        int rand = dist(rd), OTP;
        cout << "MyCash OTP: " << rand << endl;
        cout << "Enter OTP: " << endl;
        cin >> OTP;
        if (OTP != rand)
        {
            cout << "OTP does NOT matched" << endl;
            return;
        }
        if (c == 'y' && amount >= money)
        {
            amount -= money;
            cout << "Send Money Successful" << endl;
            transID++;
            time_t now = time(0);
            char *date_time = ctime(&now);
            hout << transID << "\t\t" << mobile_no << "\t\tSend-Money\t\t" << money << "\t" << amount << "\t\t" << date_time << endl;
        }
        else
        {
            cout << "Send Money Unsuccessful" << endl;
        }
    }

    void payBill()
    {
        int money, type;
        char c;
        cout << "Enter Bill Type (Gas/Electricity/Water/Internet-1/2/3/4): " << endl;
        cin >> type;

        cout << "Enter Amount: " << endl;
        cin >> money;
        cout << "Are you sure? (y/n): " << endl;
        cin >> c;
        random_device rd;
        uniform_int_distribution<int> dist(1000, 9999);
        int rand = dist(rd), OTP;
        cout << "MyCash OTP: " << rand << endl;
        cout << "Enter OTP: " << endl;
        cin >> OTP;
        if (OTP != rand)
        {
            cout << "OTP does NOT matched" << endl;
            return;
        }
        if (c == 'y' && amount >= money)
        {
            amount -= money;
            cout << "Pay Bill Successful" << endl;
            transID++;
            time_t now = time(0);
            char *date_time = ctime(&now);
            hout << transID << "\t\t" << mobile_no << "\t\tPay- Bill\t\t" << money << "\t" << amount << "\t\t" << date_time << endl;
        }
        else
        {
            cout << "Pay Bill Unsuccessful" << endl;
        }
    }

    void checkBalance()
    {
        cout << "Balance: " << amount << " Taka" << endl;
    }
};

int total = -1;

class History : public Member
{
} M[100];

int myCash()
{
    int option;
    system("cls");
    cout << "********** MyCash Menu ********" << endl;
    cout << "1. Update Me" << endl;
    cout << "2. Remove Me" << endl;
    cout << "3. Send Money" << endl;
    cout << "4. Cash-in" << endl;
    cout << "5. Cash-out" << endl;
    cout << "6. Pay Bill" << endl;
    cout << "7. Check Balance" << endl;
    cout << "8. History" << endl;
    cout << "9. Logout" << endl;
    cout << "   Enter Your option(1-9): ";
    cin >> option;
    return (option);
}

int searchMember(string y)
{
    int i;
    int flag = -1;
    for (i = 0; i <= total; i++)
    {
        if (M[i].mobile_no == y && M[i].exist == true)
            flag = i;
    }
    return (flag);
}

int mainMenu()
{
    int option;
    system("cls");
    cout << "********** MyCash Login ********" << endl;
    cout << "1. Login" << endl;
    cout << "2. Register" << endl;
    cout << "3. Exit" << endl;
    cout << "   Enter Your option(1-3): ";
    cin >> option;
    return (option);
}

void Login()
{
    string mobile_no;
    string pin;
    cout << "Enter Mobile No. (11-digit): " << endl;
    cin >> mobile_no;
    if (mobile_no[0] != '0' or mobile_no[1] != '1' or mobile_no.length() != 11)
    {
        cout << "Invalid Mobile Number" << endl;
        return;
    }
    if (searchMember(mobile_no) == -1)
    {
        cout << "Member NOT exists" << endl;
    }
    else
    {
        int id = searchMember(mobile_no);
        cout << "Enter PIN: " << endl;
        pin = pass_gen();

        if (pin == M[id].pin)
        {
            cout << "Login Successful!!!" << endl;
            getch();
            int op;
            for (;;)
            {
                op = myCash();
                // cout << "In main() option: " << op << endl;
                if (op == 9)
                {
                    cout << "Logout Successfull!!" << endl;
                    break;
                }
                switch (op)
                {
                case 1:
                    M[id].update();
                    break;
                case 2:
                    M[id].remove();
                    op = 9;
                    break;
                case 3:
                    M[id].sendMoney();
                    break;
                case 4:
                    M[id].cashIn();
                    break;
                case 5:
                    M[id].cashOut();
                    break;
                case 6:
                    M[id].payBill();
                    break;

                case 7:
                    M[id].checkBalance();
                    break;
                case 8:
                    showHistory();
                }
                if (op == 9)
                {
                    cout << "Logout Successfull!!" << endl;
                    break;
                }
                getch();
            }
        }
        else
        {
            cout << "Invalid PIN!!!" << endl;
        }
    }
}

void Register()
{
    string mobile_no, pin;
    int amount;
    string name;
    cout << "Enter Mobile No (11-digit): " << endl;
    cin >> mobile_no;
    if (mobile_no[0] != '0' or mobile_no[1] != '1' or mobile_no.length() != 11)
    {
        cout << "Invalid Mobile Number" << endl;
        return;
    }
    if (searchMember(mobile_no) == -1)
    {
        cout << "Enter Name: " << endl;
        fflush(stdin);
        getline(cin, name);
        cout << "Enter PIN: " << endl;
        pin = pass_gen();
        random_device rd;
        uniform_int_distribution<int> dist(1000, 9999);
        int rand = dist(rd), OTP;
        cout << "MyCash OTP: " << rand << endl;
        cout << "Enter OTP: " << endl;
        cin >> OTP;
        if (OTP == rand)
        {
            total++;
            M[total].mobile_no = mobile_no;
            M[total].name = name;
            M[total].pin = pin;
            M[total].exist = true;
            cout << "Registration Successful!!!" << endl;
            memout << mobile_no << "\t" << name << "\t\t" << pin << endl;
        }
        else
        {
            cout << "OTP does NOT matched!!!" << endl;
        }
    }
    else
    {
        cout << "Member already exists" << endl;
    }
}

int main()
{
    memout << "Mobile No\tName\t\t\tPIN" << endl;
    hout << "Transaction-ID\t Customer-Mobile\t Type of Transaction\t Amount\t Balance\t Date and Time" << endl;
    int op;
    for (;;)
    {
        op = mainMenu();
        if (op == 3)
        {
            cout << "ENd of Program run..." << endl;
            break;
        }
        switch (op)
        {
        case 1:
            Login();
            break;

        case 2:
            Register();
            break;
        default:
            cout << "Invalid Option" << endl;
        }
        getch();
    }
}