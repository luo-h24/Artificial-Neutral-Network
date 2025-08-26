//-------------------------------------------------------------------------------------------------------------------
//【文件名】            Layer.hpp
//【功能模块和目的】    Layer类的声明，记录所包含的神经元索引，实现逐层传输计算
//【开发者及日期】      罗昊 2025/7/29
//【更改记录】          无
//-------------------------------------------------------------------------------------------------------------------

#ifndef LAYER_HPP
#define LAYER_HPP
#include "Neuron.hpp"
#include "Synapse.hpp"
#include <vector>

//-------------------------------------------------------------------------------------------------------------------
//【类名】             Layer
//【功能】             记录所包含的神经元索引，实现逐层传输计算
//【接口说明】         私有数据成员：
//                    unsigned int m_iNeuronCount，层内神经元数量
//                    std::vector<size_t> m_NeuronIndex，层内神经元的索引
//                    
//                    私有数据成员常引用：
//                    const unsigned int& NeuronCount，获取：层内神经元数量
//                    const std::vector<size_t>&  NeuronIndex，获取：层内神经元的索引
//
//                    必备隐性行为：
//                    默认构造函数：Layer();
//                    带参构造函数：Layer(size_t StartIndex, size_t EndIndex);
//                    虚析构函数：virtual ~Layer();
//                    拷贝构造函数：Layer(const Layer& ALayer);
//                    赋值构造函数：Layer& operator=(const Layer& ALayer);
//
//                    Setters:
//                    层的关键信息设置：
//                       void LayerSet(unsigned int Count);
//                    层内神经元索引因删除某一神经元更新变化：
//                       void RemoveUpdate(const size_t& Index);
//
//                    静态函数：
//                    整合指定神经元的所有树突信息：
//                       static double Sum_Function(const std::vector<Synapse>& Synapse, size_t index);
//【开发者及日期】     罗昊 2025/7/29
//【更改记录】         无
//-------------------------------------------------------------------------------------------------------------------
class Layer{
private:
    //------------------------------------------------------------------
    //私有数据成员:
    //------------------------------------------------------------------
    //层内神经元数量，缺省为0
    unsigned int m_iNeuronCount = 0;
    //层内神经元的索引动态数组
    std::vector<size_t> m_NeuronIndex;
public:
    //------------------------------------------------------------------
    //私有数据成员的常引用:
    //------------------------------------------------------------------
    //获取层内神经元数量
    const unsigned int& NeuronCount {m_iNeuronCount};
    //获取层内神经元的索引
    const std::vector<size_t>&  NeuronIndex {m_NeuronIndex};
    //------------------------------------------------------------------
    //必备隐性行为：
    //------------------------------------------------------------------
    //默认构造函数
    Layer();
    //带参构造函数
    Layer(size_t StartIndex, size_t EndIndex);
    //虚析构函数
    virtual ~Layer() = default;
    //拷贝构造函数
    Layer(const Layer& ALayer);
    //赋值构造函数
    Layer& operator=(const Layer& ALayer);
    //------------------------------------------------------------------
    //Setters:
    //------------------------------------------------------------------
    //设置层的关键信息
    void LayerSet(unsigned int Count);
    //层内神经元索引因删除某一神经元更新变化
    void RemoveUpdate(const size_t& Index);
    //------------------------------------------------------------------
    //静态函数:
    //------------------------------------------------------------------
    //整合指定神经元的所有树突信息，未加入偏置
    static double Sum_Function(const std::vector<Synapse>& Synapse, size_t index);
};
#endif