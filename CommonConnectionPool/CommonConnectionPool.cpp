#include "CommonConnectionPool.h"
#include "public.h"

ConnectionPool* ConnectionPool::getConnectionPool()
{
	static ConnectionPool conn;
	return &conn;
}
bool ConnectionPool::loadConfigFile()
{
	FILE* pf = fopen("mysql.ini", "r");
	if (pf == nullptr)
	{
		LOG("mysql.ini is not exist!");
		return false;
	}
	while (!feof(pf))//判断文件没有读到最后一行
	{
		char line[1024] = { 0 };
		fgets(line, 1024, pf);
		string str = line;//方便处理字符串
		int index = str.find("="),enddex = str.find("\n");
		if (index == -1)//无效的配置项
		{
			continue;
		}
		string key = str.substr(0, index),
		value = str.substr(index + 1, enddex - index - 1);
		if (key == "ip") 
		{
			_ip = value;
		}
		else if (key == "port")
		{
			_port = (unsigned short)atoi(value.c_str());
		}
		else if (key == "username")
		{
			_username = value;
		}
		else if (key == "password")
		{
			_password = value;
		}
		else if (key == "dbname")
		{
			_dbname = value;
		}
		else if (key == "initSize")
		{
			_initSize = atoi(value.c_str());
		}
		else if (key == "maxSize")
		{
			_maxSize = atoi(value.c_str());
		}
		else if (key == "maxIdleTime")
		{
			_maxIdleTime = atoi(value.c_str());
		}
		else if (key == "connectionTimeout")
		{
			_connectionTimeout = atoi(value.c_str());
		}
	}
	return true;
}
ConnectionPool::ConnectionPool()
{
	if (!loadConfigFile())
	{
		LOG("加载配置文件失败");
		return;
	}
	//创建连接池的时候还没有进程，不需要考虑线程安全，所以不用互斥锁
	for (int i = 0; i < _initSize; ++i )
	{
		Connection* p = new Connection();
		p->connect(_ip, _port, _username, _password, _dbname);
		_connectionQue.push(p);
		p->setAliveTime();
		++_connectionCnt;
	}
	//启动一个生产者线程
	thread produce(std::bind(&ConnectionPool::produceConnectionTask, this));
	produce.detach();
	//启动一个线程，负责超时线程的回收
	thread scanner(std::bind(&ConnectionPool::scannerConnectionTask, this));
	scanner.detach();
}
void ConnectionPool::produceConnectionTask()
{
	while (1)
	{
		unique_lock<mutex> lock(_queMutex);
		while (!_connectionQue.empty())
		{
			_cv.wait(lock);
		}
		if (_connectionCnt < _maxSize)
		{
			Connection* p = new Connection();
			p->connect(_ip, _port, _username, _password, _dbname);
			p->setAliveTime();
			++_connectionCnt;
		}
		_cv.notify_all();
	}
}
void ConnectionPool::scannerConnectionTask()
{
	while (1)
	{
		this_thread::sleep_for(chrono::seconds(_maxIdleTime));

		unique_lock<mutex> lock(_queMutex);
		while (_connectionCnt > _initSize)
		{
			Connection* p = _connectionQue.front();
			if (p->getAliveTime() >= _maxIdleTime * 1000)
			{
				_connectionQue.pop();
				delete p;
				_connectionCnt--;
			}
			else
			{
				break;//对头的元素没超过最大空闲时间，后面的元素也不会超过
			}
		}
	}
}
//获取连接
shared_ptr<Connection> ConnectionPool::getConnection()
{
	unique_lock<mutex> lock(_queMutex);
	if (_connectionQue.empty())
	{
		_cv.wait_for(lock, chrono::milliseconds(_connectionTimeout));
		if (_connectionQue.empty())
		{
			LOG("获取连接超时...连接失败");
			return nullptr;
		}
	}
	//自定义删除器 智能指针析构会析构conneciton
	shared_ptr<Connection> sp(_connectionQue.front(), 
		[&](Connection* p) {
			unique_lock<mutex> lock(_queMutex);
			_connectionQue.push(p);
			p->setAliveTime();
		});
	_connectionQue.pop();
	_cv.notify_all();
	return sp;
}

