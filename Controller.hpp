//-------------------------------------------------------------------------------------------------------------------
//【文件名】            Controller.pp
//【功能模块和目的】     控制类Controller类的声明，无界面状态下实现要求的软件功能
//【开发者及日期】       罗昊 2025/7/29
//【更改记录】           无
//-------------------------------------------------------------------------------------------------------------------

#ifndef CONTROLLER_HPP
#define CONTROLLER_HPP

#include "Network.hpp"
#include "Neuron.hpp"
#include "Layer.hpp"
#include "Synapse.hpp"
#include "Activation_Function.hpp"
#include "ANN_TO_Network_Importer.hpp"
#include "Network_TO_ANN_Exporter.hpp"
#include <vector>
#include <cstddef>
#include <memory>
#include <string>

//宏定义枚举转字符串
#define enum_to_string(x) #x

//-------------------------------------------------------------------------------------------------------------------
//【类名】           Controller
//【功能】           单例模式的控制器类，实现没有界面的全部层级软件功能
//【接口说明】       以下：
//                  构造函数：Controller();
//                  虚析构函数：virtual ~Controller();
//                  拷贝构造函数删除 
//                  赋值构造函数删除
//                  静态函数：获取控制器实例的单例指针 GetInstance();
//                  静态数据成员：所有控制器公开成员函数返回值对应的字符串 std::string ResStr[];
//                  导入指定文件到Controller中的Network对象
//                      RES ImportNetwork(const std::string& FileName);
//                  导出Controller中的Network对象到指定文件
//                      RES ExportNetwork(const std::string& FileName);
//                  列出所有Layer对象，显示其序号和内部神经元数量、序号。
//                      RES ListLayers(LayerInfoList& Info) const;
//                  删除指定Layer对象，同时删除此Layer内部神经元及其关联的层间突触连接；
//                      RES RemoveLayer(const size_t& LayerIndex);
//                  添加一个Layer对象，添加后内部没有Neuron对象。
//                      RES AddLayer();
//                  列出指定Layer对象中的所有Neuron对象，显示其序号和偏置。
//                      RES ListLayerNeurons(NeuronInfoList& Info, const size_t& LayerIndex) const;
//                  修改指定Neuron对象包含的偏置。
//                      RES ModifyNeuronBias(double Bias, const size_t& NeuronIndex);
//                  列出指定Neuron对象的突触连接关系信息。显示格式自拟。
//                      RES ListNeuronSynapses(SynapseInfoList& Info, const size_t& NeuronIndex) const;
//                  删除指定Neuron对象。关联的Synapse也应一同删除，原连接的Neuron对象也应更新。
//                      RES RemoveNeuron(const size_t& NeuronIndex);
//                  连接指定的Neuron对象。必须是相邻Layer间、未有Synapse连接的Neuron对象才可进行连接。
//                      RES ConnectNeurons(const size_t& Index_1, const size_t& Index_2);
//                  显示模型统计信息
//                      RES ListNetworkInfo(NetworkInfo& Info) const;
//                  人工神经网络模型验证
//                      RES IsValid();
//                  人工神经网络模型推理，运行神经网络，将Input中的输入数据处理后存储在Output中
//                      RES RunNetwork(std::vector<double> Input, std::vector<double> Output);
//【开发者及日期】    罗昊 2025/7/29
//【更改记录】        无
//-------------------------------------------------------------------------------------------------------------------

class Controller{
public:
    //--------------------------------------------------------------------------
    //必备隐性行为：
    //--------------------------------------------------------------------------
    //单例模式，因此删除拷贝构造函数
    Controller(const Controller& other) = delete;
    //单例模式，因此删除赋值构造函数
    Controller& operator=(const Controller& other) = delete;
    //虚析构函数
    virtual ~Controller() = default;
private:
    //--------------------------------------------------------------------------
    //私有的必备隐性行为：
    //--------------------------------------------------------------------------
    //单例模式，因此使用private的默认构造函数
    Controller();
    //--------------------------------------------------------------------------
    //私有的静态数据成员
    //--------------------------------------------------------------------------
    //控制器实例指针，初始化为指向NULL
    static std::shared_ptr<Controller> m_pInstance;
    //存储.ann文件中的Network对象；
    Network m_Network;
public:
    //--------------------------------------------------------------------------
    //内嵌类，用于实现数据交换
    //--------------------------------------------------------------------------
    //控制器中所有public函数的返回值的枚举类
    enum class RES {
        SUCCESS                               = 0,  //成功
        LAYER_INDEX_OUT_OF_RANGE              = 1,  //层索引超出范围
        NEURON_INDEX_OUT_OF_RANGE             = 2,  //神经元索引超出范围
        SYNAPSE_INDEX_OUT_OF_RANGE            = 3,  //突触索引超出范围
        IMPORTER_ERROR                        = 4,  //导入器错误
        EXPORTER_ERROR                        = 5,  //导出器错误
        FILE_TYPE_ERROR                       = 6,  //文件类型错误
        FILE_OPEN_ERROR                       = 7,  //文件打开错误
        UNKNOWN_ERROR                         = 8,  //未知错误
        CONNECTION_ERROR                      = 9,  //神经元连接错误
        VALID                                 = 10, //神经网络结构合理
        SYNAPSE_CONNECTION_ERROR                      = 11, //神经网络环状连接
        NEURON_INVOLVE_ERROR                  = 12, //神经元参与错误
        DUPLICATE_SYNAPSE_ERROR               = 13, //重复构造突触错误
        INPUT_NUM_ERROR                       = 14  //输入数据数量错误
    };
    //信息的记录，列取
    //模型信息
    class NetworkInfo {
    public:
        std::string Name;                 //网络名称
        unsigned int LayerNum;            //层数
        unsigned int NeuronNum;           //神经元数
        unsigned int SynapseNum;          //突触数
    };

    //Layer信息
    class LayerInfo {
    public:
        size_t SelfIndex;                 //自身索引
        unsigned int NeuronNum;           //包含神经元数量
        std::vector<size_t> NeuronIndex;  //包含神经元的索引数组
    };

    //Neuron信息
    class NeuronInfo {
    public:
        size_t SelfIndex;                 //自身索引
        double Bias;                      //偏置
    };

    //Synapse信息
    class SynapseInfo {
    public:
        size_t SelfIndex;                 //自身索引
        double Weight;                    //突触权重
        int InputIndex;                   //输入方向神经元的索引
        int OutputIndex;                  //输出方向神经元的索引
    };

    //以下使用using简化名称
    //层信息列表
    using LayerInfoList = std::vector<LayerInfo>;

    //神经元信息列表
    using NeuronInfoList = std::vector<NeuronInfo>;

    //Synapse信息
    using SynapseInfoList = std::vector<SynapseInfo>;

    
    //人工神经网络模型导入,导入指定ANN文件到Controller中的Network对象
    RES ImportNetwork(const std::string& FileName);
    //人工神经网络模型导出,导出Controller中的Network对象到指定ANN文件
    RES ExportNetwork(const std::string& FileName);
    //人工神经网络模型修改
    //------------------------------------------------------------------------------------------
    //列出所有Layer对象，显示其序号和内部神经元数量、序号。显示格式自拟。
    RES ListLayers(LayerInfoList& Info) const;
    //删除指定Layer对象。同时删除此Layer内部神经元及其关联的层间突触连接；
    RES RemoveLayer(const size_t& LayerIndex);
    //添加一个Layer对象。添加后内部没有Neuron对象。
    RES AddLayer();
    //列出指定Layer对象中的所有Neuron对象，显示其序号和偏置。显示格式自拟。。
    RES ListLayerNeurons(NeuronInfoList& Info, const size_t& LayerIndex) const;
    //修改指定Neuron对象包含的偏置。
    RES ModifyNeuronBias(double Bias, const size_t& NeuronIndex);
    //列出指定Neuron对象的突触连接关系信息。显示格式自拟。
    RES ListNeuronSynapses(SynapseInfoList& Info, const size_t& NeuronIndex) const;
    //删除指定Neuron对象。关联的Synapse也应一同删除，原连接的Neuron对象也应更新。
    RES RemoveNeuron(const size_t& NeuronIndex);
    //连接指定的Neuron对象。必须是相邻Layer间、未有Synapse连接的Neuron对象才可进行连接。
    RES ConnectNeurons(const size_t& Index_1, const size_t& Index_2);
    //显示模型统计信息
    RES ListNetworkInfo(NetworkInfo& Info) const;
    //人工神经网络模型验证与推理。
    //------------------------------------------------------------------------------------------
    //人工神经网络模型验证
    RES IsValid();
    //人工神经网络模型推理，运行神经网络，将Input中的输入数据处理后存储在Output中
    RES RunNetwork(const std::vector<double>& Input, std::vector<double>& Output);
    //静态函数
    //----------------------------------------------------------------------------------------
    //获取控制器实例的单例指针
    static std::shared_ptr<Controller> GetInstance();
    //所有控制器公开成员函数返回值，对应的字符串
    static const std::string ResStr[];
};

#endif