// main.cpp : 此文件包含 "main" 函数。程序执行将在此处开始并结束。
//

#include <iostream>
#include <ctime>
#include "Connection.h"
#include "CommonConnectionPool.h"

int main()
{
    Connection conn;
    conn.connect("127.0.0.1", 3306, "root", "123456", "chat");
    /*Connection conn;
    char sql[1024] = {0};
    sprintf(sql, "insert into user(name, age, sex) values ('%s', '%d', '%s')", "zhangsan", 20, "male");
    conn.connect("127.0.0.1", 3306, "root", "123456", "chat");
    conn.update(sql);
    */
    clock_t begin = clock();
    //for (int i = 0; i < 10000; i++)
    //{
    //    /*
    //    Connection conn;
    //    char sql[1024] = { 0 };
    //    sprintf(sql, "insert into user(name, age, sex) values ('%s', '%d', '%s')", "zhangsan", 20, "male");
    //    conn.connect("127.0.0.1", 3306, "root", "123456", "chat");
    //    conn.update(sql);
    //    */
    //    ConnectionPool* cp = ConnectionPool::getConnectionPool();
    //    auto sp = cp->getConnection();
    //    char sql[1024] = { 0 };
    //    sprintf(sql, "insert into user(name, age, sex) values ('%s', '%d', '%s')", "zhangsan", 20, "male");
    //    sp->update(sql);
    //}
    
    thread t1(
        []()
        {   for (int i = 0; i < 2500; i++)
            {
                Connection conn;
                char sql[1024] = { 0 };
                sprintf(sql, "insert into user(name, age, sex) values ('%s', '%d', '%s')", "zhangsan", 20, "male");
                conn.connect("127.0.0.1", 3306, "root", "123456", "chat");
                conn.update(sql);
            }
        });
    thread t2(
        []()
        {
            for (int i = 0; i < 2500; i++)
            {
                Connection conn;
                char sql[1024] = { 0 };
                sprintf(sql, "insert into user(name, age, sex) values ('%s', '%d', '%s')", "zhangsan", 20, "male");
                conn.connect("127.0.0.1", 3306, "root", "123456", "chat");
                conn.update(sql);
            }
        });
    thread t3(
        []()
        {
            for (int i = 0; i < 2500; i++)
            {
                Connection conn;
                char sql[1024] = { 0 };
                sprintf(sql, "insert into user(name, age, sex) values ('%s', '%d', '%s')", "zhangsan", 20, "male");
                conn.connect("127.0.0.1", 3306, "root", "123456", "chat");
                conn.update(sql);
            }
        });
    thread t4(
        []()
        {
            for (int i = 0; i < 2500; i++)
            {
                Connection conn;
                char sql[1024] = { 0 };
                sprintf(sql, "insert into user(name, age, sex) values ('%s', '%d', '%s')", "zhangsan", 20, "male");
                conn.connect("127.0.0.1", 3306, "root", "123456", "chat");
                conn.update(sql);
            }
        });
	t1.join();
    t2.join();
    t3.join();
	t4.join();
    clock_t end = clock();
    std::cout << "time:" << end - begin << "ms" << std::endl;
    return 0;
}

