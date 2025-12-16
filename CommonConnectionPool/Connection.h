#pragma once
#include <string>
#include<mysql.h>
#include<ctime>
#include "public.h"
using namespace std;
class Connection {
public:
	Connection();
	~Connection();

	bool connect(string ip, unsigned short port, string user, string password, string dname);
	bool update(string sql);
	MYSQL_RES* query(string sql);
	void setAliveTime() { _aliveTime = clock();  }
	clock_t getAliveTime() const { return clock() - _aliveTime; }
private:
	MYSQL* _conn;
	clock_t _aliveTime;
};