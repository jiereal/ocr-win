#pragma once

#include "pch.h"
#include <list>
#include <uv.h>
#include "util/sdk_util.h"
#include "util/func_callback_args_util.h"

class ImCallBack
{
public:
	ImCallBack(Isolate *isolate, const Local<Function>& cbf, void* ud = NULL)
	{
		isolate_ = isolate;
		if (isolate_ != NULL)
		{
			cbf_.Reset(isolate, cbf);
		}
		ud_ = ud;
	}

	~ImCallBack(void)
	{
		cbf_.Reset();
	}

	void CallFuntion(int argc, Local<Value> argv[], Local<Value>& ret)
	{
		if (isolate_ != NULL)
		{
			Local<Context> context = isolate_->GetCurrentContext();
			ret = Local<Function>::New(isolate_, cbf_)->Call(context, Null(isolate_), argc, argv).ToLocalChecked();
		}
	}
	void CallFuntion(int argc, Local<Value> argv[])
	{
		if (isolate_ != NULL)
		{
			Local<Context> context = isolate_->GetCurrentContext();
			Local<Function>::New(isolate_, cbf_)->Call(context, Null(isolate_), argc, argv);
		}
	}

	Isolate *GetIsolate()
	{
		return isolate_;
	}

public:
	void* ud_;

private:
	Isolate *isolate_;
	Persistent<Function> cbf_;
};

class ImCommand
{
public:
	ImCommand(const std::function<void()>& closure)
		: closure_(closure)
	{

	}

	virtual ~ImCommand(void)
	{

	}

	virtual void OnCallback()
	{
		// 主线程

		if (nullptr != closure_)
		{
			closure_();
		}
	}

protected:
	std::function<void()> closure_;
};

class ImCallbackProcessor
{
public:
	ImCallbackProcessor()
	{
		uv_rwlock_init(&lock_);
	}

	virtual ~ImCallbackProcessor()
	{
		uv_rwlock_destroy(&lock_);
	}

public:
	virtual void InitAsync() = 0;

	void PostCallback(ImCommand *command)
	{
		AddImCommand(command);
		uv_async_send(&async_recv_cb_); // 发送到主线程
	}

	void AddImCommand(ImCommand *command)
	{
		uv_rwlock_wrlock(&lock_);
		command_list_.push_back(command);
		uv_rwlock_wrunlock(&lock_);
	}

	std::list<ImCommand *> GetImCommandList()
	{
		std::list<ImCommand *> ret;

		uv_rwlock_wrlock(&lock_);
		ret = command_list_;
		command_list_.clear();
		uv_rwlock_wrunlock(&lock_);

		return ret;
	}


protected:
	uv_async_t async_recv_cb_;
	uv_rwlock_t lock_;
	std::list<ImCommand *> command_list_;
};

static void NimCallbackCallback(uv_async_t * handles);

class NimCallbackImCallbackProcessor : public ImCallbackProcessor
{
public:
	NimCallbackImCallbackProcessor()
	{
		InitAsync();
	}

public:
	static NimCallbackImCallbackProcessor *GetInstance()
	{
		static NimCallbackImCallbackProcessor s_Instance;
		return &s_Instance;
	}

	void InitAsync()
	{
		uv_loop_t * default_loop = uv_default_loop();
		uv_async_init(default_loop, &async_recv_cb_, NimCallbackCallback);
	}
};

#define nim_cb NimCallbackImCallbackProcessor::GetInstance()

void NimCallbackCallback(uv_async_t* /*handles*/)
{
	std::list<ImCommand *> command_list = nim_cb->GetImCommandList();

	if (!command_list.empty())
	{
		for (std::list<ImCommand *>::const_iterator iter = command_list.begin(); iter != command_list.end(); ++iter)
		{
			ImCommand * command = *iter;
			if (command != NULL)
			{
				command->OnCallback();
				delete command;
			}
		}
	}
}