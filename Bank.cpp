#include<iostream>
#include<fstream>
#include<string.h>
#include<unistd.h>
#include<time.h>
using namespace std;
fstream file1,file2;
class Bank
{
    int Accid;
    string cst_name;
    string mobile;
    string pwd,confpwd;
    string uid;
    int type;
    double opbal,amt;
    string typee;

    public:
    void signup()
    {
        cin.ignore();
        cout<<"\t\tEnter Customer Name : ";
        getline(cin,cst_name);
        while(1)
        {
            cout<<"\n\t\tEnter Mobile Number : ";
            fflush(stdin);
            getline(cin,mobile);
            if((mobile.length()==10) && (mobile[0]=='6' || mobile[0]=='7' || mobile[0]=='8' || mobile[0]=='9'))
            {
                cout<<"\t\t|| Mobile Number is Valid ||\n";
                break;
            }
            else cout<<"\t\tInvalid Mobile Number\n";
        }
        while(1)
        {
            int flag = 0,n;
            cout<<"\t\tEnter Password : ";
            fflush(stdin);
            getline(cin,pwd);
            cout<<"\t\tEnter Confirm Password : ";
            fflush(stdin);
            getline(cin,confpwd);
            if(pwd==confpwd)
            {
                sleep(2);
                cout<<"\n\t\t-----Welcome User-----\t\t\n";
                cout<<"\n\t\t1. For Saving Account\n";
                cout<<"\n\t\t2. For Current Account\n";
                cout<<"\n\t\t0. To Exit\n";
                cout<<"\t\t";
                cin>>n;
                if(n==1)
                {
                    cout<<"\n\t\tNOTE : For Saving Account Minimum Balance is ₹1000";
                    while(1)
                    {
                        type = 1;
                        cout<<"\n\t\tEnter Opening Balance : ";
                        cin>>opbal;
                        if(opbal>=1000)
                        {
                            srand(time(NULL));
                            Accid = rand()%10000000;
                            cout<<"\t\t|| Money Deposited Successfully ||\n\n";
                            sleep(2);
                            cout<<"\t\tYour Account ID : "<<Accid<<endl;
                            flag = 1;
                            break;
                        }
                        else cout<<"\t\tBalance Insufficient\n";
                    }
                    if(flag==1) break;
                }
                else if(n==2)
                {
                    type = 2;
                    cout<<"\n\t\tNOTE : For Cuurent Account Minimum Balance is ₹2000";
                    while(1)
                    {
                        cout<<"\n\t\tEnter Opening Balance : ";
                        cin>>opbal;
                        if(opbal>=2000)
                        {
                            srand(time(NULL));
                            Accid = rand()%10000000;
                            cout<<"\t\t|| Money Deposited Successfully ||\n\n";
                            sleep(2);
                            cout<<"Your Account ID : "<<Accid<<endl;
                            flag=1;
                            break;
                        }
                        else cout<<"\t\tBalance Insufficient\n";
                    }
                    if(flag==1) break;
                }
                else if(n==0)
                {
                    cout<<"Thank You:)\n";
                   break;
                }
            }
            else
            cout<<"\n\t\tYou Have Entered Invalid Passowrd\n\n";
        }
    }
    bool deposite(double amt)
    {
        opbal += amt;
        //cout<<"\t\tAmount Deposited Successfully\n\n";
        return 1;
    }
    bool withdraw(double amt)
    {
        if((opbal-amt)>=1000)
        {
            //cout<<"\t\tAmount Withdrawed Successfully\n";
            opbal-=amt;
            return 1;
        }
        else return 0;
    }

    string get_mobile()
    {
        return mobile;
    }

    bool checkpwd(string p)
    {
        if(p==pwd) return 1;
        else return 0;
    }

    void display()
    {
        cout<<"\n\t\t=================Printing Mini Statement=================\n";
        cout<<"\t\t";
        cout<<"Name : "<<cst_name<<endl;
        cout<<"\t\t";
        cout<<"Mobile No : "<<mobile<<endl;
        cout<<"\t\t";
        cout<<"Account ID : "<<Accid<<endl;
        cout<<"\t\t";
        cout<<"Balance : "<<opbal<<endl;
        cout<<"\t\t";
        cout<<"Type of Account : ";
        //cout<<"\t\t";
        if(type==1) cout<<"Saving Account\n";
        else cout<<"Current Account\n";
    }

    double bal()
    {
        return opbal;
    }

    int accc()
    {
        return Accid;
    }
    // void rewrite(string check)
    // {
    //     typee=check;
    // }
    void transaction(string check,double amt)
    {
        //file2.open("Transaction.dat",ios::binary | ios::app);
        typee = check;
        this->amt = amt;
        //file2.write((char*)&b,sizeof(b));
        //file2.close();
    }
    void trans()
    {
        //file2.open("Transactio.dat",ios::binary | ios::in);
       // while(file2.read((char*)&b,sizeof(b)))
       // {
            cout<<"\t\t"<<typee<<" -> "<<amt<<endl;
       // }
       // file2.close();
    }
};
Bank b;
void write_signup()
{
    file1.open("Bank.dat",ios::binary | ios::app);
    b.signup();
    file1.write((char*)&b,sizeof(b));
    file1.close();
}
int write_signin()
{
    file1.open("Bank.dat",ios::binary | ios::in);
    int flag = 0;
    string mob;
    cout<<"\t\tEnter Mobile No : ";
    cin>>mob;
    while(file1.read((char*)&b,sizeof(b)))
    {
        if(mob==b.get_mobile())
        {
            cout<<"\n\t\t|| Mobile Number has Matched ||\n";
            sleep(2);
            string pwd;
            while(1)
            {
                cout<<"\n\t\tEnter Password : ";
                fflush(stdin);
                getline(cin,pwd);
                if(b.checkpwd(pwd)==1)
                {
                    flag = 1;
                    break;
                }
            }
            if(flag==1)
            {
                cout<<"\n\t\t|| Password is Correct ||\n ";
                break;
            }
        }
    }
    file1.close();
    if(flag==0)
    {
        cout<<"\t\tYou Are Not a Registered Customer\n";
        return 0;
    }
    else return 1;
}


void disp()
{
    b.display();
}

int admin_sign()
{
    string pwd,pwdd="Admin@110";
    int flag = 0;
    while(1)
    {
        cout<<"\t\tEnter Password : ";
        fflush(stdin);
        getline(cin,pwd);

        if(pwd==pwdd)
        {
            flag = 1;
            break;
        }
        else cout<<"\n\t\tInvalid Password\n";
    }
    if(flag==1) 
    {
        cout<<"\n\t\t|| You Have enterd correct password ||\n";
        sleep(2);
        return 1;
    }
    else return 0;
}

void admin_disp()
{
    file1.open("Bank.dat",ios::binary | ios::in);
    while(file1.read((char*)&b,sizeof(b)))
    {
        b.display();
        cout<<endl;
    }
    file1.close();
}
void door_acc()
{
    file1.open("Bank.dat",ios::binary | ios::in);
    while(file1.read((char*)&b,sizeof(b)))
    {
        if(b.bal()<1000)
        {
            b.display();
            cout<<endl;
        }
    }
    file1.close();
}

void depo(double amt)
{
    int flag = 0;
    file1.open("Bank.dat",ios::in | ios::binary | ios::out);
    //file2.open("Transaction.dat",ios::app | ios::binary);
    int acc;
    cout<<"\t\tEnter Account Number : ";
    cin>>acc;
    while(file1.read((char*)&b,sizeof(b)))
    {
        int l = file1.tellp();
        if(acc==b.accc()) 
        {
           if(b.deposite(amt)==1) 
           { 
            flag=1;
            file1.seekp(l-sizeof(b));
            file1.write((char*)&b,sizeof(b));
            cout<<endl;
            b.transaction("Deposited",amt);
            // file2.seekp(l-sizeof(b));
             file2.write((char*)&b,sizeof(b));
            
            //file2.close();
            break;
           }
        }
    }
    if(flag==1) cout<<"\t\t|| Money Deposited ||\n";
    else cout<<"\t\tMoney doesn't deposited\n";
    file1.close();
    
}

void with(double amt)
{
    int flag=0;
    file1.open("Bank.dat",ios::binary | ios::in | ios::out);
    //file2.open("Transaction.dat",ios::binary | ios::app);
    int acc;
    cout<<"\t\tEnter Account ID : ";
    cin>>acc;
    while((file1.read((char*)&b,sizeof(b))))
    {
        int l = file1.tellp();
        if(acc==b.accc())
        {
            if(b.withdraw(amt)==1)
            {
                flag = 1;
                file1.seekp(l-sizeof(b));
                file1.write((char*)&b,sizeof(b));
                b.transaction("Withdrawed",amt);
                cout<<endl;
               file2.write((char*)&b,sizeof(b));
                // file2.close();
                break;
            }
        }
    }
    if(flag==1) cout<<"|| Money Withdrawed Successfully || \n";
    else cout<<"\t\tMoney Doesn't Withdrawed\n";
    file1.close();
   
}

void transs()
{
    file1.open("Bank.dat",ios::binary | ios::in);
    file2.open("Transaction.dat",ios::binary | ios::in);
    string mob;
    cout<<"\t\tEnter Mobile no : ";
    cin>>mob;
    while(file1.read((char*)&b,sizeof(b)))
    {
        if(mob==b.get_mobile())
        {
            cout<<"\n";
            while(file2.read((char*)&b,sizeof(b)))
            {
                b.trans();
                cout<<endl;
            }
            break;
        }
    }
    file1.close();
    file2.close();
}
int main()
{
    //remove("Bank.dat");
    int n;
    double amt;
    while(1)
    {
        cout<<"\n\t\t*** Main Menu ***\n";
        cout<<"\t\tPress 1 -> For Admin Pannel\n";
        cout<<"\t\tPress 2 -> For Customer Pannel\n";
        cout<<"\t\tPress 0 -> To Exit\n";
        cout<<"\t\t";
        cin>>n;
        cout<<"\t\t------\n";
        if(n==0)
        {
            cout<<"\t\tThank You:)\n";
            return 0;
        }
        else if(n==1)
        {
            while(1)
            {
                cout<<"\n\t\t----->Welcome To Admin Pannel<-----";
                cout<<"\n\t\tPress 1 -> To Login\n";
                cout<<"\t\tPress 0 -> To Exit\n";
                 cout<<"\t\t";
                cin>>n;
                cout<<"\t\t------\n";
                if(n==0)
                {
                    cout<<"\n\t\tOK!\n";
                    break;
                }
                else if(n==1)
                {
                    if((admin_sign())==1)
                    {
                        while(1)
                        {
                            cout<<"\n\t\t------>Admin Menu<------";
                            cout<<"\n\t\tPress 1 -> To Show All Customer Data\n";
                            //cout<<"\n\t\tPress 2 -> To Show Door account\n";
                            //cout<<"\n\t\tPress 2 -> To Show Account with low balance\n";
                            cout<<"\n\t\tPress 2 -> To Get Transaction Details\n";
                            cout<<"\n\t\tPress 0 -> To Exit\n";
                             cout<<"\t\t";
                            cin>>n;
                            cout<<"------\n";
                            if(n==0)
                            {
                                cout<<"\n\t\tOK!\n";
                                break;
                            }
                            else if(n==1)
                            {
                                admin_disp();
                            }
                            else if(n==2)
                            {
                                transs();
                            }
                        }
                    }
                }
            }
        }
        else if(n==2)
        {
            while(1)
            {
                 cout<<"\n\t\t----->Welcome To Ciustomer Pannel<-----";
                cout<<"\n\t\tPress 1 -> For SignUP\n";
                cout<<"\t\tPress 2 -> For SignIN\n";
                cout<<"\t\tPress 0 -> To Return To Main Menu\n";
                 cout<<"\t\t";
                cin>>n;
                cout<<"\t\t------\n";
                if(n==0)
                {
                    cout<<"\n\t\tOK!!\n";
                    sleep(1);
                    break;
                }
                else if(n==1)
                {
                    write_signup();
                }
                else if(n==2)
                {
                    if(write_signin()==1)
                    {
                        while(1)
                        {
                            cout<<"\n\t\t------>Customer Menu<------";
                            cout<<"\n\t\tPress 1 -> To Deposite\n";
                            cout<<"\t\tPress 2 -> To Withdraw\n";
                            cout<<"\t\tPress 3 -> To Display\n";
                            cout<<"\t\tPress 0 -> To Return\n";
                             cout<<"\t\t";
                            cin>>n;
                            cout<<"\t\t------\n";
                            if(n==0)
                            {
                                cout<<"\t\tOk!\n";
                                sleep(1);
                                break;
                            }
                            else if(n==1)
                            {
                                cout<<"\t\tEnter the Amount which is to be deposited : ";
                                cin>>amt;
                                depo(amt);
                            }
                            else if(n==2)
                            {
                                cout<<"\t\tEnter the Amount which is to be withdrawed : ";
                                cin>>amt;
                                with(amt);
                            }
                            else if(n==3)
                            {
                                disp();
                            }
                        }
                    }
                    //else cout<<"\nSorry,Invalid\n";
                }
            }
        }
    }
    return 0;
}

                    // THAMSON