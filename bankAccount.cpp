#include <iostream>

class BankAccount{
    protected:
    int m_accountNo;
    double m_balance;
    public:
    BankAccount()
    {
        m_accountNo=0;
        m_balance=0;
    }
    void setAccountNo(int acc)
    {
        m_accountNo=acc;
    }
    int getAccountNo() const
    {
        return m_accountNo;
    }
    double getBalance() const
    {
        return m_balance;
    }
    virtual void deposit(int val)
    {       
        m_balance+=val;
    }
    virtual void withdraw(int val)
    {
        std::cout<<"Processing Withdrawal of "<<val<<" from Bank/ac...\n";
        if(val>m_balance)
        {
            std::cout<<"Insufficient balance!\n";
            return;
        }
        m_balance-=val;
        std::cout<<"withdrew "<<val<<" from Bank/ac\n\n";
    }

    virtual void print()
    {
        std::cout<<"Account Number is "<<m_accountNo<<"\n";
        std::cout<<"Account Balance is "<<m_balance<<"\n\n";
    }
};

class CheckingAccount: public BankAccount{
    private:
    BankAccount *m_bank;
    int m_interest;
    double m_minimumBal;
    double m_serviceCharge;
    public:
    CheckingAccount(BankAccount *bank)
    :m_bank{bank}
    {
        m_interest=0;
        m_minimumBal=0;
        m_serviceCharge=0;
    }
    void setInterestRate(int interest)
    {
        m_interest=interest;
    }
    int getinterestRate() const
    {
        return m_interest;
    }
    void setMinimumBal(int minimumBal)
    {
        m_minimumBal=minimumBal;
    }
    double getMinimumBal() const
    {
        return m_minimumBal;
    }
    void setServiceCharge(int serviceCharge)
    {
        m_serviceCharge=serviceCharge;
    }
    double getServiceCharge() const
    {
        return m_serviceCharge;
    }

    void print() override
    {
        double postInterestBal=m_bank->getBalance()+(m_bank->getBalance()*(m_interest/100));
        if(postInterestBal<m_minimumBal)
        {
            m_bank->withdraw(m_serviceCharge);
        }
        m_bank->print();
    }
};

class SavingsAccount: public BankAccount{
    private:
    BankAccount *m_bank;
    double m_savingBal;
    int m_interestRate;
    public:
    SavingsAccount(BankAccount *bank)
    :m_bank{bank}
    {
        m_savingBal=0;
        m_interestRate=0;
    }
    void setInterestRate(int interestRate)
    {
        m_interestRate=interestRate;
    }
    int getInterestRate() const
    {
        return m_interestRate;
    }
    void deposit(int val) override
    {
        std::cout<<"Processing deposit of "<<val<<" to Savings/ac...\n";
        m_bank->withdraw(val);
        m_savingBal+=val;
        std::cout<<"Deposited "<<val<<" from Bank/ac to Savings/ac\n\n";
    }
    double postInterestBal()
    {
        double postInterestBal=m_savingBal+(m_savingBal*(m_interestRate/100));
        return postInterestBal;
    }
    void withdraw(int val) override
    {
        std::cout<<"Processing Withdrawal of "<<val<<"...\n";
        if(val>postInterestBal())
        {
            std::cout<<"Insufficient balance!\n\n";
            return;
        }
        m_savingBal=postInterestBal();
        m_bank->deposit(val);
        m_savingBal-=val;
        std::cout<<"Withdrew "<<val<<" from Savings/ac to Bank/ac\n\n";
    }
    void print() override
    {
        m_bank->print();
        std::cout<<"Savings balance is "<<m_savingBal<<"\n\n";
    }
};

int main() {
    BankAccount *Juma=new BankAccount();
    Juma->setAccountNo(1);
    Juma->deposit(30000);
    CheckingAccount check1(Juma);
    check1.setInterestRate(10);
    check1.setServiceCharge(1000);
    check1.setMinimumBal(40000);
    check1.print();

    SavingsAccount sav1(Juma);
    sav1.setInterestRate(20);
    sav1.deposit(5000);
    sav1.withdraw(3000);
    sav1.print();

}
