#pragma once
#include<queue>
#include<mutex>
#include<string>
#include "public.h"
#include "Connection.h"
#include<atomic>
#include<thread>
#include<memory>
#include<functional>
#include<condition_variable>

class ConnectionPool
{
public:
	//获取连接池对象实例
	static ConnectionPool* getConnectionPool();
	//给外部提供接口 获取一个可用的连接 提供的是智能指针，出作用域自动释放
	shared_ptr<Connection> getConnection();
	
private:
	//连接池 单例模式 私有构造函数
	ConnectionPool();
	bool loadConfigFile();//加载配置文件
	//生产者线程函数，普通成员函数，调用必须需要一个成员对象，所以要绑定this指针
	void produceConnectionTask();
	//回收线程
	void scannerConnectionTask();
	

	queue<Connection*> _connectionQue;
	mutex _queMutex;//维护队列线程安全的互斥锁
	atomic_int _connectionCnt;//记录连接的总数 普通的++操作并不是线程安全的
	condition_variable _cv;

	string _ip;
	unsigned short _port;
	string _username;
	string _password;
	string _dbname;
	int _initSize;
	int _maxSize;
	int _maxIdleTime;//最大空闲时间
	int _connectionTimeout;//连接超时时间
	static ConnectionPool* _pconnectionPool;

};