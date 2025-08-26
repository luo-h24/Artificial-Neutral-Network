//-------------------------------------------------------------------------------------------------------------------
//【文件名】                         Controller.cpp
//【功能模块和目的】                  控制类Controller类的实现
//【开发者及日期】                    罗昊 2025/7/29
//【更改记录】                        无
//-------------------------------------------------------------------------------------------------------------------

#include "Controller.hpp"
#include "FilePorter.hpp"
#include "ANN_TO_Network_Importer.hpp"
#include "Network_TO_ANN_Exporter.hpp"
#include "Network.hpp"
#include "Layer.hpp"
#include "Neuron.hpp"
#include "Synapse.hpp"
#include <vector>
#include <cstddef>
#include <memory>
#include <string>

#include <iostream>

//控制器实例指针
std::shared_ptr<Controller> Controller::m_pInstance{ nullptr };

//所有控制器公开成员函数返回值，对应的字符串
const std::string Controller::ResStr[]{
    "SUCCESS",
    "LAYER_INDEX_OUT_OF_RANGE",
    "NEURON_INDEX_OUT_OF_RANGE",
    "SYNAPSE_INDEX_OUT_OF_RANGE",
    "IMPORTER_ERROR",
    "EXPORTER_ERROR",
    "FILE_TYPE_ERROR",
    "FILE_OPEN_ERROR",
    "UNKNOWN_ERROR",
    "CONNECTION_ERROR",
    "VALID",
    "SYNAPSE_CONNECTION_ERROR",
    "NEURON_INVOLVE_ERROR",
    "DUPLICATE_SYNAPSE_ERROR",
    "INPUT_NUM_ERROR"
};

//-------------------------------------------------------------------------------------------------------------------
//【函数名称】            Controller::Controller 
//【函数功能】            构造函数，注册.ann文件导入器和导出器
//【参数】                无
//【返回值】              无
//【开发者及日期】        罗昊 2025/7/29
//【更改记录】            无
//-------------------------------------------------------------------------------------------------------------------
Controller::Controller(){
    //注册导入器
    ANN_TO_Network_Importer::RegisterImporter();
    //注册导出器
    Network_TO_ANN_Exporter::RegisterExporter();
}

//-------------------------------------------------------------------------------------------------------------------
//【函数名称】            Controller::GetInstance
//【函数功能】            获取控制器实例的单例指针,若为空则创建一个新的实例
//【参数】                无
//【返回值】              控制器实例的单例指针
//【开发者及日期】        罗昊 2025/7/29
//【更改记录】            无
//-------------------------------------------------------------------------------------------------------------------
std::shared_ptr<Controller> Controller::GetInstance(){
    if (m_pInstance == nullptr) {
        m_pInstance = std::shared_ptr<Controller>(new Controller);
    }
    return m_pInstance;
}

//-------------------------------------------------------------------------------------------------------------------
//【函数名称】            Controller::ImportNetwork
//【函数功能】            导入指定文件到Controller中的Network对象
//【参数】                输入参数: const std::string& FileName 文件名
//【返回值】              RES 返回导入结果
//【开发者及日期】        罗昊 2025/7/29
//【更改记录】            无
//-------------------------------------------------------------------------------------------------------------------
Controller::RES Controller::ImportNetwork(const std::string& FileName){
    try {
        //创建导入器
        ANN_TO_Network_Importer importer;
        //导入模型
        m_Network = importer.Import(FileName);
    }
    catch (const ANN_TO_Network_Importer::FILE_OPEN_FAILED& e) {
        //文件打开失败
        return RES::FILE_OPEN_ERROR;
    }
    catch (const ANN_TO_Network_Importer::INVALID_FILE_EXTENSION& e) {
        //文件扩展名错误
        return RES::FILE_TYPE_ERROR;
    }
    return RES::SUCCESS;
}

//-------------------------------------------------------------------------------------------------------------------
//【函数名称】            Controller::ExportNetwork
//【函数功能】            导出Controller中的Network对象到指定ANN文件
//【参数】                输入参数: const std::string& FileName 文件名
//【返回值】              RES 返回导出结果
//【开发者及日期】        罗昊 2025/7/2
//【更改记录】            无
//-------------------------------------------------------------------------------------------------------------------
Controller::RES Controller::ExportNetwork(const std::string& FileName){
     try {
        //创建导出器
        Network_TO_ANN_Exporter exporter;
        //导出模型
        exporter.Export(FileName, m_Network);
    }
    catch (const Network_TO_ANN_Exporter::FILE_OPEN_FAILED& e) {
        //文件打开失败
        return RES::FILE_OPEN_ERROR;
    }
    catch (const Network_TO_ANN_Exporter::INVALID_FILE_EXTENSION& e) {
        //文件扩展名错误
        return RES::FILE_TYPE_ERROR;
    }
    return RES::SUCCESS;
}

//-------------------------------------------------------------------------------------------------------------------
//【函数名称】            Controller::ListLayers
//【函数功能】            列出所有Layer对象，显示其序号和内部神经元数量、序号
//【参数】                输入参数: 无
//                       输出参数：LayerInfoList& Info，层信息列表
//【返回值】              RES 返回函数执行结果
//【开发者及日期】        罗昊 2025/7/29
//【更改记录】            无
//-------------------------------------------------------------------------------------------------------------------
Controller::RES Controller::ListLayers(LayerInfoList& Info) const{
    //先清空
    Info.clear();
    //逐一生成并添加信息
    for (size_t i = 0; i < m_Network.LayerCount; i++) {
        LayerInfo TempInfo;
        TempInfo.NeuronNum = m_Network.Layers[i].NeuronCount;
        TempInfo.SelfIndex = i;
        TempInfo.NeuronIndex = m_Network.Layers[i].NeuronIndex;
        Info.push_back(TempInfo);
    }
    return RES::SUCCESS;
}

//-------------------------------------------------------------------------------------------------------------------
//【函数名称】            Controller::RemoveLayer
//【函数功能】            删除指定Layer对象，同时删除此Layer内部神经元及其关联的层间突触连接
//【参数】                输入参数: const size_t& LayerIndex，指定删除层的索引
//                       输出参数：无
//【返回值】              RES 返回删除结果
//【开发者及日期】        罗昊 2025/7/29
//【更改记录】            无
//-------------------------------------------------------------------------------------------------------------------
Controller::RES Controller::RemoveLayer(const size_t& LayerIndex){
    //越界错误
    if (LayerIndex >= m_Network.LayerCount) {
        return RES::LAYER_INDEX_OUT_OF_RANGE;
    }
    //调用函数删除指定层
    m_Network.LayerRemove(LayerIndex);
    return RES::SUCCESS;
}

//-------------------------------------------------------------------------------------------------------------------
//【函数名称】            Controller::AddLayer
//【函数功能】            添加一个Layer对象
//【参数】                无
//【返回值】              RES 返回添加结果
//【开发者及日期】        罗昊 2025/7/29
//【更改记录】            无
//-------------------------------------------------------------------------------------------------------------------
Controller::RES Controller::AddLayer(){
    m_Network.LayerAdd(Layer());
    return RES::SUCCESS;
}

//-------------------------------------------------------------------------------------------------------------------
//【函数名称】            Controller::ListLayerNeurons
//【函数功能】            列出指定Layer对象中的所有Neuron对象，显示其序号和偏置
//【参数】                输入参数:
//                           const size_t& LayerIndex，指定显示层的索引
//                       输出参数：
//                           NeuronInfoList& Info，指定层所有神经元的信息列表
//【返回值】              RES 返回函数操作结果
//【开发者及日期】        罗昊 2025/7/29
//【更改记录】            无
//-------------------------------------------------------------------------------------------------------------------
Controller::RES Controller::ListLayerNeurons(NeuronInfoList& Info, const size_t& LayerIndex) const{
    //越界错误
    if (LayerIndex >= m_Network.LayerCount) {
        return RES::LAYER_INDEX_OUT_OF_RANGE;
    }
    //先清空
    Info.clear();
    //逐一生成并添加信息
    for (size_t i = 0; i < m_Network.Layers[LayerIndex].NeuronCount; i++) {
        NeuronInfo TempInfo;
        TempInfo.SelfIndex = m_Network.Layers[LayerIndex].NeuronIndex[i];
        TempInfo.Bias = m_Network.Neurons[TempInfo.SelfIndex].Bias;
        Info.push_back(TempInfo);
    }
    return RES::SUCCESS;
}

//-------------------------------------------------------------------------------------------------------------------
//【函数名称】            Controller::ModifyNeuronBias
//【函数功能】            修改指定Neuron对象包含的偏置
//【参数】                输入参数:
//                           double Bias，偏置值
//                           const size_t& NeuronIndex，指定神经元的索引
//                       输出参数：无
//【返回值】              RES 返回修改结果
//【开发者及日期】        罗昊 2025/7/29
//【更改记录】            无
//-------------------------------------------------------------------------------------------------------------------
Controller::RES Controller::ModifyNeuronBias(double Bias, const size_t& NeuronIndex){
    if (NeuronIndex >= m_Network.NeuronCount) {
        return RES::NEURON_INDEX_OUT_OF_RANGE;
    }
    m_Network.NeuronBiasSet(Bias, NeuronIndex);
    return RES::SUCCESS;
}

//-------------------------------------------------------------------------------------------------------------------
//【函数名称】            Controller::ListNeuronSynapses
//【函数功能】            列出指定Neuron对象的突触连接关系信息
//【参数】                输入参数:
//                           const size_t& NeuronIndex，指定神经元的索引
//                       输出参数：
//                           SynapseInfoList& Info，指定神经元连接的所有突触信息列表
//【返回值】              RES 返回函数操作结果
//【开发者及日期】        罗昊 2025/7/29
//【更改记录】            无
//-------------------------------------------------------------------------------------------------------------------
Controller::RES Controller::ListNeuronSynapses(SynapseInfoList& Info, const size_t& NeuronIndex) const{
    //越界错误
    if (NeuronIndex >= m_Network.NeuronCount) {
        return RES::NEURON_INDEX_OUT_OF_RANGE;
    }
    //先清空
    Info.clear();
    //逐一生成并添加信息
    for (size_t i = 0; i < m_Network.SynapseCount; i++) {
        if (m_Network.Synapses[i].InputNeuronIndex == NeuronIndex || m_Network.Synapses[i].OutputNeuronIndex == NeuronIndex) {
            SynapseInfo TempInfo;
            TempInfo.SelfIndex = i;
            TempInfo.Weight = m_Network.Synapses[i].Weight;
            TempInfo.InputIndex = m_Network.Synapses[i].InputNeuronIndex;
            TempInfo.OutputIndex = m_Network.Synapses[i].OutputNeuronIndex;
            Info.push_back(TempInfo);
        }
    }
    return RES::SUCCESS;
}

//-------------------------------------------------------------------------------------------------------------------
//【函数名称】            Controller::RemoveNeuron
//【函数功能】            删除指定Neuron对象，关联的Synapse也应一同删除，原连接的Neuron对象也应更新
//【参数】                输入参数:
//                           const size_t& NeuronIndex，指定神经元的索引
//                       输出参数：无
//【返回值】              RES 返回删除结果
//【开发者及日期】        罗昊 2025/7/29
//【更改记录】            无
//-------------------------------------------------------------------------------------------------------------------
Controller::RES Controller::RemoveNeuron(const size_t& NeuronIndex){
    //越界错误
    if (NeuronIndex >= m_Network.NeuronCount) {
        return RES::NEURON_INDEX_OUT_OF_RANGE;
    }
    //调用函数删除指定神经元
    m_Network.NeuronRemove(NeuronIndex);
    return RES::SUCCESS;
}

//-------------------------------------------------------------------------------------------------------------------
//【函数名称】            Controller::ConnectNeurons
//【函数功能】            连接指定的Neuron对象，必须是相邻Layer间、未有Synapse连接的Neuron对象才可进行连接
//【参数】                输入参数:
//                           const size_t& Index_1，指定连接的一个神经元索引
//                           const size_t& Index_2，指定连接的另一个神经元索引
//                       输出参数：无
//【返回值】              RES 返回连接结果
//【开发者及日期】        罗昊 2025/7/29
//【更改记录】            无
//-------------------------------------------------------------------------------------------------------------------
Controller::RES Controller::ConnectNeurons(const size_t& Index_1, const size_t& Index_2){
    //先判断是否符合连接条件
    if (m_Network.NeuronConnection(Index_1, Index_2)) {
        return RES::CONNECTION_ERROR;
    }
    int IndexGap = m_Network.Neurons[Index_1].LayerIndex - m_Network.Neurons[Index_2].LayerIndex;
    if (IndexGap != 1 && IndexGap != -1) {
        return RES::CONNECTION_ERROR;
    }
    //创建联系Synapse连接两个Neuron对象
    if (IndexGap == 1) {
        Synapse NewSynapse(1.0, Index_2, Index_1);
        m_Network.SynapseAdd(NewSynapse);
    } else {
        Synapse NewSynapse(1.0, Index_1, Index_2);
        m_Network.SynapseAdd(NewSynapse);
    }
    return RES::SUCCESS;
}

//------------------------------------------------------------------------------------------------------------------
//【函数名称】            Controller::ListNetworkInfo
//【函数功能】            显示模型统计信息
//【参数】                输入参数:
//                           NetworkInfo& Info，人工神经网络信息
//                       输出参数：无
//【返回值】              RES 返回函数操作结果
//【开发者及日期】        罗昊 2025/7/29
//【更改记录】            无
//-------------------------------------------------------------------------------------------------------------------
Controller::RES Controller::ListNetworkInfo(NetworkInfo& Info) const{
    //列出模型信息
    Info.Name = m_Network.NetworkName;
    Info.LayerNum = m_Network.LayerCount;
    Info.NeuronNum = m_Network.NeuronCount;
    Info.SynapseNum = m_Network.SynapseCount;
    return RES::SUCCESS;
}

//-------------------------------------------------------------------------------------------------------------------
//【函数名称】            Controller::IsValid
//【函数功能】            人工神经网络模型验证
//【参数】                无
//【返回值】              RES 返回验证结果
//【开发者及日期】        罗昊 2025/7/29
//【更改记录】            无
//-------------------------------------------------------------------------------------------------------------------
Controller::RES Controller::IsValid(){
    //验证是否连接正确
    for (auto& synapse : m_Network.Synapses) {
        if ((synapse.InputNeuronIndex == -1) && (synapse.OutputNeuronIndex >= 0)) {
            if (m_Network.Neurons[synapse.OutputNeuronIndex].LayerIndex != 0) {
                return RES::SYNAPSE_CONNECTION_ERROR;
            }
        } else if ((synapse.OutputNeuronIndex == -1) && synapse.InputNeuronIndex >= 0) {
            if (m_Network.Neurons[synapse.InputNeuronIndex].LayerIndex != (m_Network.LayerCount - 1)) {
                return RES::SYNAPSE_CONNECTION_ERROR;
            }
        } else if (synapse.OutputNeuronIndex >= 0 && synapse.InputNeuronIndex >= 0){
            if ((m_Network.Neurons[synapse.OutputNeuronIndex].LayerIndex - m_Network.Neurons[synapse.InputNeuronIndex].LayerIndex) != 1) {
                return RES::SYNAPSE_CONNECTION_ERROR;
            }
        } else {
            return RES::UNKNOWN_ERROR;
        }  
    }
    //验证是否所有神经元都参与了数据传输
    bool Input;
    bool Output;
    for (size_t i = 0; i < m_Network.NeuronCount; i++) {
        Input = false;
        Output = false;
        for (auto& synapse : m_Network.Synapses) {
            if (synapse.OutputNeuronIndex == i) {
                Input = true;
            }
            if (synapse.InputNeuronIndex == i) {
                Output = true;
            }
        }
        if (!(Input && Output)) {
            return RES::NEURON_INVOLVE_ERROR;
        }
    }
    //验证是否能够正常输入输出，是否有重复的Synapse
    for (size_t i = 0; i < m_Network.SynapseCount - 1; i++) {
        for (size_t j = i + 1; j < m_Network.SynapseCount; j++) {
            if ((m_Network.Synapses[i].InputNeuronIndex == m_Network.Synapses[j].InputNeuronIndex) && (m_Network.Synapses[i].OutputNeuronIndex == m_Network.Synapses[j].OutputNeuronIndex)) {
                return RES::DUPLICATE_SYNAPSE_ERROR;
            }
        }
    }
    return RES::VALID;
}

//-------------------------------------------------------------------------------------------------------------------
//【函数名称】            Controller::RunNetwork
//【函数功能】            人工神经网络模型推理，运行神经网络，将Input中的输入数据处理后存储在Output中
//【参数】                输入参数:
//                          std::vector<double> Input，输入数据数组
//                       输出参数：
//                          std::vector<double> Output，输出数据数组
//【返回值】              RES 返回推理运行结果
//【开发者及日期】        罗昊 2025/7/29
//【更改记录】            无
//-------------------------------------------------------------------------------------------------------------------
Controller::RES Controller::RunNetwork(const std::vector<double>& Input, std::vector<double>& Output){
    //处理异常：输入数据数量
    if (Input.size() != m_Network.Layers[0].NeuronCount) {
        return RES::INPUT_NUM_ERROR;
    }
    //先处理输入数据的问题
    for (size_t i = 0; i < Input.size(); i++) {
        for (size_t j = 0; j < m_Network.SynapseCount; j++) {
            if (m_Network.Synapses[j].OutputNeuronIndex == m_Network.Layers[0].NeuronIndex[i] && m_Network.Synapses[j].InputNeuronIndex == -1) {
                m_Network.SynapseInput(Input[i], j);
            }//输入对应的Synapse中
        }
    }
    //层间单向传输
    double Sum = 0.0;
    double TempInput = 0.0;
    for (auto& layer : m_Network.Layers) {
        for (auto& index : layer.NeuronIndex) {
            Sum = Layer::Sum_Function(m_Network.Synapses, index) + m_Network.Neurons[index].Bias;//树突总合信息+神经元偏置
            m_Network.NeuronSumSet(Sum, index);//信号整合完毕
            TempInput = m_Network.Neurons[index].GetSignal();//信号激活完成
            for (size_t i = 0; i < m_Network.SynapseCount; i++) {
                if (m_Network.Synapses[i].InputNeuronIndex == index) {
                    m_Network.SynapseInput(TempInput, i);
                }
            }//传输到下一层
        }
    }
    //输出数据加载
    //先清空
    Output.clear();
    //按最后一层的索引顺序逐一加载到Input中
    for (auto& index : m_Network.Layers[m_Network.LayerCount - 1].NeuronIndex) {
        for (auto& synapse : m_Network.Synapses) {
            if (synapse.InputNeuronIndex == index) {
                std::cout << index << " : " << synapse.GetSignal() << std::endl;
                Output.push_back(synapse.GetSignal());
            }
        }
    }
    return RES::SUCCESS;
}