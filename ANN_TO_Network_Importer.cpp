//-------------------------------------------------------------------------------------------------------------------
//【文件名】            ANN_TO_Network_Importer.cpp
//【功能模块和目的】     ANN_TO_Network_Importer类的实现
//【开发者及日期】      罗昊 2025/7/29
//【更改记录】          无
//-------------------------------------------------------------------------------------------------------------------

#include "ANN_TO_Network_Importer.hpp"
#include "Neuron.hpp"
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <iostream>
#include <memory>

//-------------------------------------------------------------------------------------------------------------------
//【函数名称】       ANN_TO_Network_Importer::ANN_TO_Network_Importer
//【函数功能】       构造函数,手动触发基类构造函数，指定文件扩展名为.ANN
//【参数】           无
//【返回值】         无
//【开发者及日期】   罗昊 2025/7/29
//【更改记录】       无
//-------------------------------------------------------------------------------------------------------------------
ANN_TO_Network_Importer::ANN_TO_Network_Importer() : Importer<Network>(std::string(".ANN")) {
    //调用基类构造函数
}

//-------------------------------------------------------------------------------------------------------------------
//【函数名称】       ANN_TO_Network_Importer::Import
//【函数功能】       导入ANN文件到Network对象
//【参数】           输入参数：
//                     const std::string& FileName，文件名
//                  输出参数：无
//【返回值】         Network Network对象
//【开发者及日期】   罗昊 2025/7/29
//【更改记录】       无
//-------------------------------------------------------------------------------------------------------------------
Network ANN_TO_Network_Importer::Import(const std::string& FileName) const {
    //创建对象
    Network network;
    //打开文件
    std::ifstream File(FileName);
    //检查文件后缀名是否正确
    CheckFileExtension(FileName, "ANN");
    //检查文件是否打开成功
    CheckFileOpen(File);
    std::vector<Layer> Layers;
    std::vector<Neuron> Neurons;
    std::vector<Synapse> Synapses;
    //读取文件
    std::string line;
    int iLayer = 0;//Layer计数器
    while(std::getline(File, line)) {
        //将一行字符串存入字符串流
        std::istringstream iss(line);
        //读取第一个字符串
        std::string type;
        iss >> type;
        if (type == "G") {
            //读取network名字
            std::string Name;
            iss >> Name;
            network.NetworkNameSet(Name);
        } else if (type == "N") {
            double Bias;
            int Activation;
            iss >> Bias >> Activation;
            Neurons.push_back(Neuron(Bias, Activation));
        } else if (type == "L") {
            size_t index_1;
            size_t index_2;
            iss >> index_1 >> index_2;
            Layers.push_back(Layer(index_1, index_2));
            for (size_t i = index_1; i <= index_2 ; i++) {
                Neurons[i].LayerIndexSet(iLayer);
            }
            iLayer++;
        } else if (type == "S") {
            int inNeuron, outNeuron;
            double Weight;
            iss >> inNeuron >> outNeuron >> Weight;
            Synapses.push_back(Synapse(Weight, inNeuron, outNeuron));
        } else {
            //忽略其他内容
        }
    }
    for (const auto& Layer : Layers) {
        network.LayerAdd(Layer);
    }
    for (const auto& Neuron :  Neurons) {
        network.NeuronAdd(Neuron);
    }
    for (const auto& Synapse : Synapses) {
        network.SynapseAdd(Synapse);
    }
    
    File.close();
    return network;
}

//-------------------------------------------------------------------------------------------------------------------
//【函数名称】       ANN_TO_Network_Importer::Import
//【函数功能】       传入Network对象和文件名，导入ANN文件到Network对象
//【参数】           输入参数：
//                     const std::string& FileName，文件名
//                  输出参数：
//                     Network& AT，Network对象
//【返回值】         无
//【开发者及日期】   罗昊 2025/7/29
//【更改记录】       无
//-------------------------------------------------------------------------------------------------------------------
void ANN_TO_Network_Importer::Import(const std::string& FileName, Network& AT) const{
    AT = Import(FileName);
}

//-------------------------------------------------------------------------------------------------------------------
//【函数名称】       ANN_TO_Network_Importer::RegisterImporter
//【函数功能】       注册.ann文件导入器
//【参数】           无
//【返回值】         无
//【开发者及日期】   罗昊 2025/7/29
//【更改记录】       无
//-------------------------------------------------------------------------------------------------------------------
void ANN_TO_Network_Importer::RegisterImporter(){
    Importer<Network>::RegisterImporter<ANN_TO_Network_Importer>();
}