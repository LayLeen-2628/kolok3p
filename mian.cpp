#include <iostream>
#include <string>
#include <ostream>


using namespace std;

class B
{
public:
    virtual ~B() = default;
    virtual void print(ostream& out) const = 0;
    virtual B* copy() const = 0;
    friend ostream& operator<<(ostream& out, const B& ob)
    {
	ob.print(out);
	return (out << endl);
    }
//    B& operator=(const B& other)
    //  {
//	if (this != &other)
//	    copy(other);
//	return *this;
    //  }
};


class P1 : public B
{
    string * p_str;

public:
    P1() : p_str(new string("")) {}
    P1(const char * c_str) : p_str(new string(c_str)) {}
    P1(const P1& other) : p_str(new string(*other.p_str)) {}
    ~P1() { delete p_str; }

    void print(ostream& out) const override { out << *p_str; }
    B* copy() const override { return new P1(*this); }

    P1& operator=(const P1& other)
    {
	if (this != &other)
	{
	    *p_str = string(*other.p_str);
	}

	return *this;
    }

    friend P1 operator+(const char * c_str, const P1& ob)
    {
	P1 tmp;
	*tmp.p_str = c_str + *ob.p_str;
	return tmp;
    }

    P1& operator+=(const char *c_str)
    {
	*p_str += c_str;
	return *this;
    }
};


class P2 : public B
{
protected:
    P1* p_p1;
public:
    P2() : p_p1(new P1()) {}
    P2(const char *c_str) : p_p1(new P1(c_str)) {}
    P2(const P2& other) : p_p1(new P1(*other.p_p1)) {}
    virtual ~P2() { delete p_p1; }

    void print(ostream& out) const override { p_p1->print(out); }
    B* copy() const override { return new P2(*this); }

    P2& operator=(const P2& other)
    {
	if (this != &other)
	{
	    *(p_p1) = *other.p_p1;
	}

	return *this;
    }

    P2& operator+=(const char* c_str)
    {
	*p_p1 += c_str;
	return *this;
    }
};

class P3 : public P2
{
    int i;
public:
    P3() : P2(), i(0) {}
    P3(const char *c_str, int num) : P2(c_str), i(num) {}
    P3(const P3& other) : P2(other), i(other.i) {}

    void print(ostream& out) const override { P2::print(out); cout << ' ' << i; }
    B* copy() const override { return new P3(*this); }

    P3& operator=(const P3& other)
    {
	if (this != &other)
	{
	    i = other.i;
	    P2::operator=(other);
	}

	return *this;
    }

    P3& operator+=(int num)
    {
	i += num;
	return *this;
    }
};

void kopia_danych(B** tab1, B** tab2, size_t count)
{
    for (size_t i = 0; i < count; i++)
	tab2[i] = tab1[i]->copy();
}

int main()
{
    const P1 *wsk1 = new P1("Ala");
    const P2 *wsk2 = new P2("koty");
    const P3 *wsk3 = new P3("ma", 2);

    P1 x; x = *wsk1; delete wsk1;
    P2 y; y = *wsk2; delete wsk2;
    P3 z; z = *wsk3; delete wsk3;

    B* tab1[3];

    tab1[0] = new P1(x);
    tab1[1] = new P3(z);
    tab1[2] = new P2(y);
    
    for (size_t i = 0; i < 3; i++)
	cout << *tab1[i];
    
    for (size_t i = 0; i < 3; i++)
	delete tab1[i];

    cout << "**** 3 ****" << endl;

    x = "Mala " + x;
    z += 2;

    tab1[0] = new P1(x);
    tab1[1] = new P3(z);
    tab1[2] = new P2(y);

    for (size_t i = 0; i < 3; i++)
	cout << *tab1[i];

    cout << "*** 4 ***" << endl;

    B* tab2[3];
    
    kopia_danych(tab1, tab2, 3);
    *static_cast<P2*>(tab2[2]) += " i psa.";
   
    for (size_t i = 0; i < 3; i++)
	delete tab1[i];
    
    for (size_t i = 0; i < 3; i++)
	cout << *tab2[i];
    
    for (size_t i = 0; i < 3; i++)
	delete tab2[i];

    cout << "*** 5 ***" << endl;
    
    return 0;
}
