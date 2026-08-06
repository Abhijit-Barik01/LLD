#include<iostream>
using namespace std;

class Singletone{

	private:
		static Singletone* instance;
		Singletone(){};

	public:
		Singletone(const Singletone&)=delete;
		Singletone& operator=(const Singletone&)=delete;

	       static Singletone* getInstance()
		{

			if(!instance)

			{
				cout<<"instance created";
				instance = new Singletone();
			}
		
		return instance;
		}
	};

Singletone* Singletone::instance = nullptr;

int main()
{
Singletone* S =  Singletone::getInstance();
return 0;

}

