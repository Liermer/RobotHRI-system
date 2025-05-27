# FSM说明

本项目是多层有限状态机的实现，包括最基本的FSM数据结构和用在Rehab软件上的状态机具体实现，本FSM的设计理念为模块化设计，每个子状态机都可以单独作为一个任务运行，也可以把整体FSM作为一个任务运行。
基本实现思路是每一个状态分为2种类型，single state和mult state

>single state, 即该状态为单个状态，不包含子状态机
>mult state, 即该状态为多个状态，包含若干个状态，即一个或多个子状态机

上诉2种基本状态类型的配合构成了有限状态机（FSM）的基本结构，每一个状态在运行时如果还包含子状态机，则还应当运行子状态机的FSM，这样构成了一个大结构的多层有限状态机。

整体状态机的数据结构设计包括FSMState和FSM两种构造的数据类型
第一种为state类型，表示的是状态，分为单个状态和多个状态组成的状态机两种类型。
```c
typedef struct FSM_STATE_
{
    char name[32];
    int id;
    StateType state_type;
    StateStatus state_status;
    struct FSM_STATE_ *next_state;

    void (*initialState)(void);
    void (*intoState)(void);
    void (*exitState)(void);
    unsigned int (*checkCondition)(void);
    void (*runState)(void);
}FSMState;
```

状态机FSM
```c
typedef struct
{
    char name[32];
    FSMState *current_state;
    FSMState *state_queue_head;

    void (*initializeFSM)(void);
    void (*exitFSM)(void);
    void (*runFSM)(void);
}FSM;
```

状态机(FSM)的基本组成元素为状态(FSMState)，状态与状态之间通过状态转移函数进行切换。
状态的基本函数有:
```c
void initialState(); ///< 状态初始化函数，包括状态本身的初始化和其他变量的初始化
void intoState(); ///< 状态进入函数，进入状态时的操作，如申请内存空间等
void exitState(); ///< 状态退出函数，退出状态时的操作，如资源释放
unsigned int checkCondition(); ///< 状态转移条件检查，返回值是下一个状态的ID
void runState(); ///< 状态保持函数，即本状态的运行函数
void showState(); ///< 打印状态的基本信息
```
状态机的基本函数有:
```c
void initialFSM(); ///< 状态机初始化函数，包括状态本身的初始化和其他变量的初始化
void addStateToFSM(); ///< 为状态机加入新的状态
void removeStateFromFSM(); ///< 从状态机移除某个状态
void runFSM(); ///< 运行状态机
void showFSM(); ///< 打印状态机中的所有状态信息
```

以上只是列出基本函数名称，实际操作稍有不同，具体详细内容请参考示例代码。
在初始化所有状态机完成以后，只需要调用一个最上层的接口runFSM，并传入顶层状态机即可。具体的，每一个子功能的实现，可以在该子状态机的运行函数runState中灵活进行，可以调用其他功能模块来实现该状态应有的功能。而状态机的转移条件函数也是开放的，可以自由设定转移条件和转移范围。条件函数的返回值默认为0，表示不进行状态的转移，继续保持目前的状态，为其他值时表示条件符合转移到对应的状态。
```c
unsigned int checCondition()
{
  if(time > 10)
  {
    return STATE_ID_1;
  }
  else if(time > 30)
  {
    return STATE_ID_2;
  }
  else
  {
    return 0; // kept by default, zero means do not transfer state
  }
}
```
状态保持函数中可以自由设定在运行该状态时可以进行的操作
```c
void runState()
{
  /// the following three functions are vritual function, we can define it by ourselves
  sampleSensorValue();
  CalcualteMotorOutput();
  filterHandle();
}
```

<font color=blue>Rehab FSM图示</font>
<div align="center">
<img src="FSM.PNG" width = "750" height = "350" alt="capture point x" align="center"/>
</div>
