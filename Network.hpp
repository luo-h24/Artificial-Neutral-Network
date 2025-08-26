//-------------------------------------------------------------------------------------------------------------------
//【文件名】            Network.hpp
//【功能模块和目的】    Network类的声明，储存并处理Layer，Neruon，Synapse
//【开发者及日期】      罗昊 2025/7/29
//【更改记录】          无
//-------------------------------------------------------------------------------------------------------------------

#ifndef NETWORK_HPP
#define NETWORK_HPP
#include <vector>
#include <string>
#include "Layer.hpp"
#include "Neuron.hpp"
#include "Synapse.hpp"

//-------------------------------------------------------------------------------------------------------------------
//【类名】             Network
//【功能】             储存并处理Layer，Neruon，Synapse
//【接口说明】         私有数据成员：
//                    std::vector<Layer> m_Layer，神经网络内含层的动态数组
//                    std::vector<Neuron> m_Neuron，神经网络内含神经元的动态数组
//                    std::vector<Synapse> m_Synapse，神经网络内含突触的动态数组
//                    unsigned int m_LayerCount，神经网络内含层的数量
//                    unsigned int m_NeuronCount，神经网络内含神经元的数量
//                    unsigned int m_SynapseCount，神经网络内含突触的数量
//                    std::string m_NetworkName，神经网络的名称
//
//                    私有数据成员常引用：
//                    const std::string& NetworkName，获取：神经网络的名称
//                    const unsigned int& LayerCount，获取：神经网络内含层的数量
//                    const unsigned int& NeuronCount，获取：神经网络内含神经元的数量
//                    const unsigned int& SynapseCount，获取：神经网络内含突触的数量
//                    const std::vector<Layer>& Layers，获取：神经网络内含层的动态数组
//                    const std::vector<Neuron>& Neurons，获取：神经网络内含神经元的动态数组
//                    const std::vector<Synapse>& Synapses，获取：神经网络内含突触的动态数组
//
//                    必备隐性行为：
//                    默认构造函数：Network();
//                    虚析构函数：virtual ~Network();
//                    拷贝构造函数：Network(const Network& other);
//                    赋值构造函数：Network& operator=(const Network& other);
//
//                    Setters：
//                    人工神经网络名称修改：
//                        void NetworkNameSet(std::string Name);
//                    添加一层，初始时无内含神经元： 
//                        void LayerAdd(const Layer& Layer);
//                    添加神经元：
//                        void NeuronAdd(const Neuron& Neuron);
//                    添加突触连接：
//                        void SynapseAdd(const Synapse& Synapse);
//                    删除指定层：
//                        void LayerRemove(const size_t Index);
//                    删除指定神经元：
//                        void NeuronRemove(const size_t Index);
//                    删除指定突触：
//                        void SynapseRemove(const size_t Index);
//                    修改/设置指定神经元的偏置Bias：
//                        void NeuronBiasSet(double Bias, const size_t& Index);
//                    设置指定神经元的所有树突传入信息整合值：
//                        void NeuronSumSet(double Sum, const size_t& Index);
//                    设置指定突触的输入信息值：
//                        void SynapseInput(double input, const size_t& Index);
//
//                    Getters：
//                    检测两个神经元之间是否已经有突触连接，返回bool值：
//                        bool NeuronConnection(const size_t& Index_1, const size_t& Index_2) const;
//【开发者及日期】     罗昊 2025/7/29
//【更改记录】         无
//-------------------------------------------------------------------------------------------------------------------
class Network{
private:
    //------------------------------------------------------------------
    //私有数据成员
    //------------------------------------------------------------------
    //神经网络内含层的动态数组，缺省为空
    std::vector<Layer> m_Layer {};
    //神经网络内含神经元的动态数组，缺省为空
    std::vector<Neuron> m_Neuron {};
    //神经网络内含突触的动态数组，缺省为空
    std::vector<Synapse> m_Synapse {};
    //神经网络内含层的数量
    unsigned int m_LayerCount = 0;
    //神经网络内含神经元的数量
    unsigned int m_NeuronCount = 0;
    //神经网络内含突触的数量
    unsigned int m_SynapseCount = 0;
    //神经网络的名称
    std::string m_NetworkName = "Network";
public:
    //------------------------------------------------------------------
    //私有数据成员的常引用
    //------------------------------------------------------------------
    //获取神经网络的名称
    const std::string& NetworkName {m_NetworkName};
    //获取神经网络内含层的数量
    const unsigned int& LayerCount {m_LayerCount};
    //获取神经网络内含神经元的数量
    const unsigned int& NeuronCount {m_NeuronCount};
    //获取神经网络内含突触的数量
    const unsigned int& SynapseCount {m_SynapseCount};
    //获取神经网络内含层的动态数组
    const std::vector<Layer>& Layers {m_Layer};
    //获取神经网络内含神经元的动态数组
    const std::vector<Neuron>& Neurons {m_Neuron};
    //获取神经网络内含突触的动态数组
    const std::vector<Synapse>& Synapses {m_Synapse};
    //------------------------------------------------------------------
    //必备隐性行为：
    //------------------------------------------------------------------
    //默认构造函数
    Network() = default;
    //虚析构函数
    virtual ~Network() = default;
    //拷贝构造函数
    Network(const Network& other);
    //赋值构造函数
    Network& operator=(const Network& other);
    //------------------------------------------------------------------
    //Setters:
    //------------------------------------------------------------------
    //人工神经网络名称修改
    void NetworkNameSet(std::string Name);
    //添加一层，初始时无内含神经元
    void LayerAdd(const Layer& Layer);
    //添加神经元
    void NeuronAdd(const Neuron& Neuron);
    //添加突触连接
    void SynapseAdd(const Synapse& Synapse);
    //删除指定层
    void LayerRemove(const size_t& Index);
    //删除指定神经元
    void NeuronRemove(const size_t& Index);
    //删除指定突触
    void SynapseRemove(const size_t& Index);
    //修改/设置指定神经元的偏置Bias
    void NeuronBiasSet(double Bias, const size_t& Index);
    //设置指定神经元的所有树突传入信息整合值
    void NeuronSumSet(double Sum, const size_t& Index);
    //设置指定突触的输入信息值
    void SynapseInput(double input, const size_t& Index);
    //------------------------------------------------------------------
    //Getters:
    //------------------------------------------------------------------
    //检测两个神经元之间是否已经有突触连接，返回bool值
    bool NeuronConnection(const size_t& Index_1, const size_t& Index_2) const;
};
#endif