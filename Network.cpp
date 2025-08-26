//-------------------------------------------------------------------------------------------------------------------
//【文件名】               Network.cpp
//【功能模块和目的】       Network类的实现
//【开发者及日期】         罗昊 2025/7/29
//【更改记录】             无
//-------------------------------------------------------------------------------------------------------------------

#include "Network.hpp"
#include <vector>
#include <memory>

//-------------------------------------------------------------------------------------------------------------------
//【函数名称】            Network::Network
//【函数功能】            拷贝构造函数
//【参数】                输入参数:
//                          const Network& other，Network拷贝对象
//                       输出参数：无
//【返回值】              无
//【开发者及日期】        罗昊 2025/7/29
//【更改记录】            无
//-------------------------------------------------------------------------------------------------------------------
Network::Network(const Network& other) : m_Layer(other.m_Layer), m_NetworkName(other.m_NetworkName){
    m_LayerCount = other.m_LayerCount;
    m_NeuronCount = other.m_NeuronCount;
    m_SynapseCount = other.m_SynapseCount;
    m_Neuron = other.m_Neuron;
    m_Synapse = other.m_Synapse;
}

//-------------------------------------------------------------------------------------------------------------------
//【函数名称】            Network::operator=
//【函数功能】            赋值构造函数
//【参数】                输入参数:
//                          const Network& other，Network赋值对象
//                       输出参数：无
//【返回值】              Network&，Network对象
//【开发者及日期】        罗昊 2025/7/29
//【更改记录】            无
//-------------------------------------------------------------------------------------------------------------------
Network& Network::operator=(const Network& other){
    if (this != &other) {
        m_LayerCount = other.m_LayerCount;
        m_NeuronCount = other.m_NeuronCount;
        m_SynapseCount = other.m_SynapseCount;
        m_Layer = other.m_Layer;
        m_Neuron = other.m_Neuron;
        m_Synapse = other.m_Synapse;
        m_NetworkName = other.m_NetworkName;
    }
    return *this;
}

//-------------------------------------------------------------------------------------------------------------------
//【函数名称】            Network::NetworkNameSet
//【函数功能】            人工神经网络名称修改
//【参数】                输入参数:
//                          std::string Name，神经网络名称
//                       输出参数：无
//【返回值】              无
//【开发者及日期】        罗昊 2025/7/29
//【更改记录】            无
//-------------------------------------------------------------------------------------------------------------------
void Network::NetworkNameSet(std::string Name){
    m_NetworkName = Name;
}

//-------------------------------------------------------------------------------------------------------------------
//【函数名称】            Network::LayerAdd
//【函数功能】            添加一层，初始时无内含神经元
//【参数】                输入参数:
//                          const Layer& Layer，待添加的层对象
//                       输出参数：无
//【返回值】              无
//【开发者及日期】        罗昊 2025/7/29
//【更改记录】            无
//-------------------------------------------------------------------------------------------------------------------
void Network::LayerAdd(const Layer& Layer){
    m_Layer.push_back(Layer);
    m_LayerCount += 1;
}

//-------------------------------------------------------------------------------------------------------------------
//【函数名称】            Network::NeuronAdd
//【函数功能】            添加神经元
//【参数】                输入参数:
//                          const Neuron& Neuron，待添加的神经元对象
//                       输出参数：无
//【返回值】              无
//【开发者及日期】        罗昊 2025/7/29
//【更改记录】            无
//-------------------------------------------------------------------------------------------------------------------
void Network::NeuronAdd(const Neuron& Neuron){
    m_Neuron.push_back(Neuron);
    m_NeuronCount += 1;
}

//-------------------------------------------------------------------------------------------------------------------
//【函数名称】            Network::SynapseAdd
//【函数功能】            添加突触连接
//【参数】                输入参数:
//                          const Synapse& Synapse，待添加的突触对象
//                       输出参数：无
//【返回值】              无
//【开发者及日期】        罗昊 2025/7/29
//【更改记录】            无
//-------------------------------------------------------------------------------------------------------------------
void Network::SynapseAdd(const Synapse& Synapse){
    m_Synapse.push_back(Synapse);
    m_SynapseCount += 1;
}

//-------------------------------------------------------------------------------------------------------------------
//【函数名称】            Network::LayerRemove
//【函数功能】            删除指定层
//【参数】                输入参数:
//                          const size_t& Index，指定删除的层索引
//                       输出参数：无
//【返回值】              无
//【开发者及日期】        罗昊 2025/7/29
//【更改记录】            无
//-------------------------------------------------------------------------------------------------------------------
void Network::LayerRemove(const size_t& Index){
   m_Layer.erase(m_Layer.begin() + Index);
   m_LayerCount -= 1;
   for (size_t i = 0; i < m_NeuronCount; i++) {
        if (m_Neuron[i].LayerIndex == Index) {
            NeuronRemove(i);
        } else {
            if (m_Neuron[i].LayerIndex > Index) {
            m_Neuron[i].LayerIndexSet(m_Neuron[i].LayerIndex - 1);
            }
        }
   }
}

//-------------------------------------------------------------------------------------------------------------------
//【函数名称】            Network::NeuronRemove
//【函数功能】            删除指定神经元
//【参数】                输入参数:
//                          const size_t& Index，指定删除的神经元索引
//                       输出参数：无
//【返回值】              无
//【开发者及日期】        罗昊 2025/7/29
//【更改记录】            无
//-------------------------------------------------------------------------------------------------------------------
void Network::NeuronRemove(const size_t& Index){
    m_Neuron.erase(m_Neuron.begin() + Index);
    m_NeuronCount -= 1;
    for (auto& layer : m_Layer) {
        layer.RemoveUpdate(Index);
    }
    for (size_t i =0; i < m_SynapseCount; i++) {
        if (m_Synapse[i].InputNeuronIndex == Index || m_Synapse[i].OutputNeuronIndex == Index) {
            m_Synapse.erase(m_Synapse.begin() + i);
            m_SynapseCount -= 1;
            i--;
        } else {
            if (m_Synapse[i].InputNeuronIndex > Index) {
                m_Synapse[i].SynapseInputSet(m_Synapse[i].InputNeuronIndex - 1);
            }
            if (m_Synapse[i].OutputNeuronIndex > Index) {
                m_Synapse[i].SynapseOutputSet(m_Synapse[i].OutputNeuronIndex - 1);
            }
        }
    }
}

//-------------------------------------------------------------------------------------------------------------------
//【函数名称】            Network::SynapseRemove
//【函数功能】            删除指定突触
//【参数】                输入参数:
//                          const size_t& Index，指定删除的突触索引
//                       输出参数：无
//【返回值】              无
//【开发者及日期】        罗昊 2025/7/29
//【更改记录】            无
//-------------------------------------------------------------------------------------------------------------------
void Network::SynapseRemove(const size_t& Index){
    m_Synapse.erase(m_Synapse.begin() + Index);
    m_SynapseCount -= 1;
}

//-------------------------------------------------------------------------------------------------------------------
//【函数名称】            Network::NeuronBiasSet
//【函数功能】            修改/设置指定神经元的偏置Bias
//【参数】                输入参数:
//                          double Bias，神经元偏置
//                          const size_t& Index，指定神经元的索引
//                       输出参数：无
//【返回值】              无
//【开发者及日期】        罗昊 2025/7/29
//【更改记录】            无
//-------------------------------------------------------------------------------------------------------------------
void Network::NeuronBiasSet(double Bias, const size_t& Index){
    m_Neuron[Index].BiasSet(Bias);
}

//-------------------------------------------------------------------------------------------------------------------
//【函数名称】            Network::NeuronSumSet
//【函数功能】            设置指定神经元的所有树突传入信息整合值
//【参数】                输入参数:
//                          double Sum，神经元所有树突传入信息整合值，未加入偏置
//                          const size_t& Index，指定神经元的索引
//                       输出参数：无
//【返回值】              无
//【开发者及日期】        罗昊 2025/7/29
//【更改记录】            无
//-------------------------------------------------------------------------------------------------------------------
void Network::NeuronSumSet(double Sum, const size_t& Index){
    m_Neuron[Index].SumSiganlSet(Sum);
}

//-------------------------------------------------------------------------------------------------------------------
//【函数名称】            Network::SynapseInput
//【函数功能】            设置指定突触的输入信息值
//【参数】                输入参数:
//                          double Input，突触输入信息值
//                          const size_t& Index，指定突触的索引
//                       输出参数：无
//【返回值】              无
//【开发者及日期】        罗昊 2025/7/29
//【更改记录】            无
//-------------------------------------------------------------------------------------------------------------------
void Network::SynapseInput(double input, const size_t& Index){
    m_Synapse[Index].InputSet(input);
}

//-------------------------------------------------------------------------------------------------------------------
//【函数名称】            Network::NeuronConnection
//【函数功能】            检测两个神经元之间是否已经有突触连接
//【参数】                输入参数:
//                          const size_t& Index_1，指定神经元1的索引
//                          const size_t& Index_2，指定神经元2的索引
//                       输出参数：无
//【返回值】              bool，两神经元间是否有突触连接
//【开发者及日期】        罗昊 2025/7/29
//【更改记录】            无
//-------------------------------------------------------------------------------------------------------------------
bool Network::NeuronConnection(const size_t& Index_1, const size_t& Index_2) const{
    for (auto& synapse : Synapses) {
        if (synapse.InputNeuronIndex == Index_1 && synapse.OutputNeuronIndex == Index_2) {
            return true;
        } else if (synapse.InputNeuronIndex == Index_2 && synapse.OutputNeuronIndex == Index_1) {
            return true;
        } else {
            //其他情况不处理
        }
    }
    return false;
}