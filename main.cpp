#include <iostream>
#include <fstream>
using namespace std;

class Account
{
private:
    string firstName;
    string lastName;
    string phone;
    int balance = 0;
    string password;
    bool LoginStatus = false;
    int loginRounds = 0;

public:
    int SignUp()
    {
        cout << ".........SignUp New Account..........." << endl;
        cout << "Enter First Name: ";
        cin >> firstName;

        cout << "Enter Last Name: ";
        cin >> lastName;

        cout << "Enter Phone Number: ";
        cin >> phone;

        cout << "Enter Password (4 digits PIN): ";
        cin >> password;

        fstream signupFileInput("userdata.txt", ios::out);
        if (firstName != "" && lastName != "" && phone != "" && password != "")
        {
            if (password.length() == 4)
            {
                signupFileInput << firstName << endl;
                signupFileInput << lastName << endl;
                signupFileInput << phone << endl;
                signupFileInput << balance << endl;
                signupFileInput << password << endl;
            }
            else
            {
                cout << "Password must be 4 digits." << endl;
                return 0;
            }
        }
        else
        {
            cout << "All fields are required." << endl;
            return 0;
        }
        firstName = "";
        lastName = "";
        phone = "";
        balance = 0;
        password = "";

        return 0;
    };
    int Login()
    {
        cout << ".........Login Account............" << endl;
        cout << "Enter First Name: ";
        cin >> firstName;

        cout << "Enter Last Name: ";
        cin >> lastName;

        cout << "Enter Password: ";
        cin >> password;

        fstream LoginFileInput("userdata.txt", ios::in);
        string tempFirstName, tempLastName, tempPassword, tempPhone, tempBalance;

        if (LoginFileInput.is_open())
        {
            LoginFileInput >> tempFirstName;
            LoginFileInput >> tempLastName;
            LoginFileInput >> tempPhone;
            LoginFileInput >> tempBalance;
            LoginFileInput >> tempPassword;

            LoginFileInput.close();
        };

        if (tempFirstName == firstName && tempLastName == lastName && tempPassword == password)
        {
            cout << "Login Successfuly." << endl;
            loginRounds = 5;
            fstream LoginFileOutput("usertoken.txt", ios::out);
            if (LoginFileOutput.is_open())
            {
                LoginFileOutput << loginRounds;

                LoginFileOutput.close();
            }

            firstName = "";
            lastName = "";
            phone = "";
            balance = 0;
            password = "";
            loginRounds = 0;
            return 0;
        }
        else
        {
            cout << "Invalid Details." << endl;
            loginRounds = 0;
            return 0;
        }
    }

    int LoginWithPassword()
    {
        fstream LoginFileInput("usertoken.txt", ios::in);
        LoginFileInput >> loginRounds;

        if (loginRounds > 0)
        {
            string line;
            int LineNumber = 0;
            cout << "Enter Password: ";
            cin >> password;

            fstream LoginFileData("userdata.txt", ios::in);
            string tempPassword;

            if (LoginFileData.is_open())
            {
                while (getline(LoginFileData, line))
                {
                    if (LineNumber == 4)
                    {
                        tempPassword = line;
                    }
                    LineNumber++;
                }
                LoginFileData.close();
            };

            if (tempPassword == password)
            {
                fstream LoginTokenOutput("usertoken.txt", ios::out);
                loginRounds = loginRounds - 1;
                if (LoginTokenOutput.is_open())
                {
                    LoginTokenOutput << loginRounds;
                    LoginTokenOutput.close();
                }
                LoginStatus = true;
                return 0;
            }
            else
            {
                cout << "You entered Wrong Password." << endl;
                LoginStatus = false;
                return 0;
            }
        }
        else
        {
            Login();
        }
    }
    int ShowData()
    {
        int NumberLine = 0;
        string line;
        LoginWithPassword();
        if (LoginStatus == true)
        {
            fstream DataFile("userdata.txt", ios::in);

            if (DataFile.is_open())
            {
                cout << ".........Your Data........." << endl;
                while (getline(DataFile, line))
                {
                    if (NumberLine == 0)
                    {
                        cout << "First Name: " << line << endl;
                    }
                    else if (NumberLine == 1)
                    {
                        cout << "Last Name: " << line << endl;
                    }
                    else if (NumberLine == 2)
                    {
                        cout << "Phone Number: " << line << endl;
                    }
                    else if (NumberLine == 3)
                    {
                        cout << "Balance: " << line << endl;
                    }
                    else if (NumberLine == 4)
                    {
                        cout << "Password: " << line << endl;
                    }

                    NumberLine++;
                }

                DataFile.close();
            }

            return 0;
        }
        else
        {
            cout << "No Data Found." << endl;
            return 0;
        }
    }
    friend class ATM_Machine;
};

class ATM_Machine
{
private:
    int transectionBalance;

public:
    int Withdrawal(Account account)
    {
        account.LoginWithPassword();
        if (account.LoginStatus == true)
        {
            int numberLine = 0;
            string line;
            int OldBalance;
            string f_name;
            string l_name;
            string phone_n;
            int totalAmount;
            string pass;

            cout << "........Withdrawal Your Amount.........." << endl;
            cout << "Enter Amount: ";
            cin >> transectionBalance;

            fstream WithDrawalFileData("userdata.txt", ios::in);
            if (WithDrawalFileData.is_open())
            {
                while (getline(WithDrawalFileData, line))
                {
                    if (numberLine == 0)
                    {
                        f_name = line;
                    }
                    else if (numberLine == 1)
                    {
                        l_name = line;
                    }
                    else if (numberLine == 2)
                    {
                        phone_n = line;
                    }
                    else if (numberLine == 3)
                    {
                        OldBalance = stoi(line);
                    }
                    else if (numberLine == 4)
                    {
                        pass = line;
                    }
                    numberLine++;
                }
                WithDrawalFileData.close();
            }

            if (transectionBalance > OldBalance || transectionBalance <= 0)
            {
                cout << "You entered Invalid balance." << endl;
                return 0;
            }
            else
            {
                totalAmount = OldBalance - transectionBalance;

                fstream WithdrawalFileDataOutput("userdata.txt", ios::out);
                if (WithdrawalFileDataOutput.is_open())
                {
                    WithdrawalFileDataOutput << f_name << endl;
                    WithdrawalFileDataOutput << l_name << endl;
                    WithdrawalFileDataOutput << phone_n << endl;
                    WithdrawalFileDataOutput << totalAmount << endl;
                    WithdrawalFileDataOutput << pass << endl;

                    WithdrawalFileDataOutput.close();
                }

                cout << "Balance Withdrawal Successfuly." << endl;
                cout << "Full Name is: " << f_name << " " << l_name << endl;
                cout << "Phone Number is: " << phone_n << endl;
                cout << "Withdrawal Balance is: " << transectionBalance << endl;
                cout << "Account Total Balance is: " << totalAmount << endl;
            }
            return 0;
        }
        else
        {
            cout << "You Entered Invalid Data." << endl;
            return 0;
        }
    }
    int Deposite(Account account)
    {
        account.LoginWithPassword();
        if (account.LoginStatus == true)
        {
            int numberLine = 0;
            string line;
            int OldBalance;
            string f_name;
            string l_name;
            string phone_n;
            int totalAmount;
            string pass;

            cout << "........Deposite Amount.........." << endl;
            cout << "Enter Amount: ";
            cin >> transectionBalance;

            fstream DepositeFileData("userdata.txt", ios::in);
            if (DepositeFileData.is_open())
            {
                while (getline(DepositeFileData, line))
                {
                    if (numberLine == 0)
                    {
                        f_name = line;
                    }
                    else if (numberLine == 1)
                    {
                        l_name = line;
                    }
                    else if (numberLine == 2)
                    {
                        phone_n = line;
                    }
                    else if (numberLine == 3)
                    {
                        OldBalance = stoi(line);
                    }
                    else if (numberLine == 4)
                    {
                        pass = line;
                    }
                    numberLine++;
                }
                DepositeFileData.close();
            }

            totalAmount = transectionBalance + OldBalance;

            fstream DepositeFileDataOutput("userdata.txt", ios::out);
            if (DepositeFileDataOutput.is_open())
            {
                DepositeFileDataOutput << f_name << endl;
                DepositeFileDataOutput << l_name << endl;
                DepositeFileDataOutput << phone_n << endl;
                DepositeFileDataOutput << totalAmount << endl;
                DepositeFileDataOutput << pass << endl;

                DepositeFileDataOutput.close();
            }

            cout << "Amount Deposite Successfuly." << endl;
            cout << "Full Name is: " << f_name << " " << l_name << endl;
            cout << "Phone number is: " << phone_n << endl;
            cout << "Deposite Amount is: " << transectionBalance << endl;
            cout << "Account Total Balance is: " << totalAmount << endl;

            return 0;
        }
        else
        {
            cout << "You entered invalid details." << endl;
            return 0;
        }
    }
};

int main()
{
    int code = 6;
    Account account;
    ATM_Machine atm;

    cout << "............Welcome to Our ATM............." << endl;
    while (code != 0)
    {
        cout << "Enter Code (1 for Signup | 2 for Login | 3 for Show Data | 4 for Deposite | 5 for Withdrawal | 0 for Exit ): ";
        cin >> code;

        if (code == 1)
        {
            account.SignUp();
        }
        else if (code == 2)
        {
            account.Login();
        }
        else if (code == 3)
        {
            account.ShowData();
        }
        else if (code == 4)
        {
            atm.Deposite(account);
        }
        else if (code == 5)
        {
            atm.Withdrawal(account);
        }
        else if (code == 0)
        {
            exit(0);
        }
    }

    return 0;
}