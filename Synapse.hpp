//-------------------------------------------------------------------------------------------------------------------
//【文件名】           Synapse.hpp
//【功能模块和目的】    Synapse类的声明，连解不同的神经元或连接神经元与外界，实现信号传输
//【开发者及日期】     罗昊 2025/7/29
//【更改记录】         无
//-------------------------------------------------------------------------------------------------------------------

#ifndef SYNAPSE_HPP
#define SYNAPSE_HPP

//-------------------------------------------------------------------------------------------------------------------
//【类名】             Synapse
//【功能】             连接不同的神经元，实现神经元间信息的传输与处理
//【接口说明】         私有成员：
//                    double m_Input，传输入神经元的信息
//                    double m_dWeight，突触处理信息时的权重
//                    int m_InputNeuronIndex，突触连接的信息来源处神经元索引
//                    int m_OutputNeuronIndex，突触连接的信息传递去向神经元索引
//
//                    常引用：
//                    const double& Input，引用：传输入神经元的信息
//                    const double& Weight，引用：突触处理信息时的权重
//                    const int& InputNeuronIndex，引用：突触连接的信息来源处神经元索引
//                    const int& OutputNeuronIndex，引用：突触连接的信息传递去向神经元索引
//
//                    必备隐性行为：
//                    默认构造函数：Synapse();
//                    带参构造函数：Synapse(double Weight, int InputIndex, int OutputIndex);
//                    虚析构函数：virtual ~Synapse();
//                    拷贝构造函数：Synapse(const Synapse& other);
//                    赋值构造函数：Synapse& operator=(const Synapse& other);
//
//                    Setters:
//                    Synapse突触类关键信息设置：
//                       void SynapseSet(double Weight, int InIndex, int OutIndex);
//                    Synapse输入值设置：
//                       void InputSet(double input);
//                    Synapse权重Weight设置：
//                       void SynapseWeightSet(double Weight);
//                    Synapse输入神经元索引设置：
//                       void SynapseInputSet(int InIndex);
//                    Synapse输出神经元索引设置：
//                       void SynapseOutputSet(int OutIndex);
//
//                    Getters:
//                    获取Synapse最终传出的信息：
//                       double GetSignal() const;
//【开发者及日期】     罗昊 2025/7/29
//【更改记录】         无
//-------------------------------------------------------------------------------------------------------------------
class Synapse{
private:
    //------------------------------------------------------------------
    //私有数据成员
    //------------------------------------------------------------------
    //突触输入值
    double m_dInput = 0.0;            
    //突触处理信息时权重值
    double m_dWeight = 1.0;           
    //突触输入神经元索引
    int m_InputNeuronIndex = -1;       
    //突触输出神经元索引
    int m_OutputNeuronIndex = -1;    
public:
    //------------------------------------------------------------------
    //私有数据成员的常引用：
    //------------------------------------------------------------------
    //获取突触输入值
    const double& Input {m_dInput};
    //获取突触处理信息时权重值
    const double& Weight {m_dWeight};
    //获取突触输入神经元索引
    const int& InputNeuronIndex {m_InputNeuronIndex};
    //获取输出神经元索引
    const int& OutputNeuronIndex {m_OutputNeuronIndex};
    //------------------------------------------------------------------
    //必备隐性行为：
    //------------------------------------------------------------------
    //默认构造函数
    Synapse();
    //带参构造函数
    Synapse(double Weight, int InputIndex, int OutputIndex);
    //虚析构函数
    virtual ~Synapse() = default;
    //拷贝构造函数
    Synapse(const Synapse& other);
    //赋值构造函数
    Synapse& operator=(const Synapse& other);
    //------------------------------------------------------------------
    //Setters:
    //------------------------------------------------------------------
    //Synapse突触类关键信息设置
    void SynapseSet(double Weight = 1.0, int InIndex = -1, int OutIndex = -1);
    //Synapse输入值设置
    void InputSet(double input);
    //Synapse权重Weight设置
    void SynapseWeightSet(double Weight);
    //Synapse输入神经元索引设置
    void SynapseInputSet(int InIndex);
    //Synapse输出神经元索引设置
    void SynapseOutputSet(int OutIndex);
    //------------------------------------------------------------------
    //Getters:
    //------------------------------------------------------------------
    //获取Synapse最终传出的信息
    double GetSignal() const;
}; 
#endif