#pragma once
#include <thread>
#include <memory>


class CThread {
public:
	CThread();
	~CThread();


	CThread(const CThread& rhs) = delete;
	CThread& operator=(const CThread& rhs) = delete;

	void Start();//Æô¶¯Ïß³Ì


	virtual void Stop() = 0;

	void Join();

protected:
	virtual void Run() = 0;

private:
	void ThreadProc();

protected:
	bool m_bStop = false;
private:
	std::shared_ptr<std::thread> m_spThread;
};