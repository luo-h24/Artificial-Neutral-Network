//-------------------------------------------------------------------------------------------------------------------
//【文件名】                         Activation_Function.cpp
//【功能模块和目的】                 Activation_Function类的实现
//【开发者及日期】                   罗昊 2025/7/29
//【更改记录】                       无
//-------------------------------------------------------------------------------------------------------------------

#include "Activation_Function.hpp"
#include <cmath>

//-------------------------------------------------------------------------------------------------------------------
//【函数名称】       Activation_Function::Activate
//【函数功能】       根据输入激活类型，实现相应激活函数的功能
//【参数】           输入参数：
//                     int Activation，激活函数类型值
//                     double Sum_Signal，神经元树突信息整合值
//                  输出参数：无
//【返回值】         double，激活函数处理后的信息值
//【开发者及日期】   罗昊 2025/7/29
//【更改记录】       无
//-------------------------------------------------------------------------------------------------------------------
double Activation_Function::Activate(int Activation, double Sum_Signal){
    double res = 0.0;//最终信息值
    switch (static_cast<ActivationType>(Activation)) {//转换成枚举型ActivationType，分情况处理
        case Sigmoid: {
            double Temp = std::exp(0.0 - Sum_Signal);
            res = 1.0 / (1.0 + Temp);
            break;
        }
        case Tanh: {
            double Temp_1 = std::exp(Sum_Signal);
            double Temp_2 = std::exp(0.0 - Sum_Signal);
            res = (Temp_1 - Temp_2) / (Temp_1 + Temp_2);
            break;
        }
        case ReLU: {
            res = (Sum_Signal >= 0) ? Sum_Signal : 0.0;
            break;
        }
        default: {//线性处理
            res = Sum_Signal;
            break;
        }
    }
    return res;
}