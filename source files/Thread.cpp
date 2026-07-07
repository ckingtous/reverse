#include "pch.h"
#include "Thread.h"
#include <functional>
CThread::CThread()
{
}

CThread::~CThread()
{
}

void CThread::Start()
{
    // 使用 std::bind 将成员函数绑定为线程回调，传入 this 指针。
    m_spThread.reset(new std::thread(std::bind(&CThread::ThreadProc, this)));
}

// ThreadProc: 线程实际入口，调用派生类实现的 Run()
void CThread::ThreadProc()
{
    // 将控制权交给派生类实现的 Run 方法
    Run();
}
