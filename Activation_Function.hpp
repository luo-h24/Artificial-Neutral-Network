//-------------------------------------------------------------------------------------------------------------------
//【文件名】           Activation_Function.hpp
//【功能模块和目的】   Activation_Function类的声明，通过枚举实现不同种类的激活函数功能
//【开发者及日期】     罗昊 2025/7/29
//【更改记录】         无
//-------------------------------------------------------------------------------------------------------------------

#ifndef ACTIVATION_FUNCTION_HPP
#define ACTIVATION_FUNCTION_HPP

//-------------------------------------------------------------------------------------------------------------------
//【类名】             Activation_Function
//【功能】             通过枚举实现不同种类的激活函数功能
//【接口说明】         必备隐性行为：
//                    默认构造函数：Activation_Function()；
//                    虚析构函数：virtual ~Activation_Function()；
//                    删除拷贝构造函数
//                    删除赋值构造函数
//
//                    静态函数：
//                    激活函数：
//                       static double Activate(int Activation, double Sum_Signal);
//【开发者及日期】     罗昊 2025/7/29
//【更改记录】         无
//-------------------------------------------------------------------------------------------------------------------

//通过枚举区分不同的激活函数类型[Line, Sigmoid, Tanh, ReLU...]
enum ActivationType {Line, Sigmoid, Tanh, ReLU};

class Activation_Function{
public:
    //------------------------------------------------------------------
    //必备隐性行为：
    //------------------------------------------------------------------
    //默认构造函数
    Activation_Function() = default;
    //虚析构函数
    virtual ~Activation_Function() = default;
    //功能类无法拷贝构造，删除拷贝构造函数
    Activation_Function(const Activation_Function& other) = delete;
    //功能类无法赋值构造，删除赋值构造函数
    Activation_Function& operator=(const Activation_Function& other) = delete;
    //------------------------------------------------------------------
    //静态函数：
    //------------------------------------------------------------------
    //激活函数
    static double Activate(int Activation, double Sum_Signal);
};
#endif