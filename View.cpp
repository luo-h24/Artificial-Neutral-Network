//-------------------------------------------------------------------------------------------------------------------
//【文件名】                View.cpp
//【功能模块和目的】        界面类View类的实现
//【开发者及日期】          罗昊 2025/7/29
//【更改记录】              无
//-------------------------------------------------------------------------------------------------------------------

#include "View.hpp"
#include "Controller.hpp"
#include <string>
#include <vector>
#include <memory>
#include <cstddef>
#include <iostream>

//使用using声明使代码更简洁
using namespace std;
using RES = Controller::RES;
using NetworkInfo = Controller::NetworkInfo;
using NeuronInfo = Controller::NeuronInfo;
using LayerInfo = Controller::LayerInfo;
using SynapseInfo = Controller::SynapseInfo;
using LayerInfoList = Controller::LayerInfoList;
using NeuronInfoList = Controller::NeuronInfoList;
using SynapseInfoList = Controller::SynapseInfoList;

//-------------------------------------------------------------------------------------------------------------------
//【函数名称】            View::View
//【函数功能】            默认构造函数，作为程序入口，调用显示主菜单
//【参数】                无
//【返回值】              无
//【开发者及日期】        罗昊 2025/7/29
//【更改记录】            无
//-------------------------------------------------------------------------------------------------------------------
View::View(){
    cout << "Welcome to Artifacial Neural Network Constructor!" << endl;
    cout << "luo-h24@mails.tsinghua.edu.cn" << endl;
    cout << "LuoHao 2025/7/23" << endl;
    cout << ShowMainMenu() << endl;
}

//-------------------------------------------------------------------------------------------------------------------
//【函数名称】            View::ShowMainMenu
//【函数功能】            显示主菜单界面
//【参数】                无
//【返回值】              string 作者信息字符串
//【开发者及日期】        罗昊 2025/7/29
//【更改记录】            无
//-------------------------------------------------------------------------------------------------------------------
string View::ShowMainMenu() const{
    //获取实例指针
    shared_ptr<Controller> controller = Controller::GetInstance();
    //用户键入选择
    string choice;
    //循环显示列表
    while (choice != "1" && choice != "2" && choice != "3" && choice != "4" && choice != "5" && choice != "6" && choice != "7") {
        cout << "-------------------------------------" << endl;
        cout << "Please choose from the follwing options:" << endl;
        cout << "1. Import Network" << endl;
        cout << "2. Export Network" << endl;
        cout << "3. Edit Network" << endl;
        cout << "4. List Info" << endl;
        cout << "5. IsValid Network" << endl;
        cout << "6. Run The Network" << endl;
        cout << "7. Exit" <<endl;
        cout << "Your Choice (1/2/3/4/5/6/7): ";
        //读取用户选择
        getline(cin, choice);
        if (choice == "1") {
            cout << ShowImportNetwork() << endl;
        } else if (choice == "2") {
            cout << ShowExportNetwork() << endl;
        } else if (choice == "3") {
            cout << ShowEditNetwork() << endl;
        } else if (choice == "4") {
            cout << ShowListInfo() << endl;
        } else if (choice == "5") {
            cout << ShowIsValid() << endl;
        } else if (choice == "6") {
            cout << ShowRunning() << endl;
        } else if (choice == "7") {
            cout << "-------------------------------------" << endl;
            cout << "Ending" << endl;
            cout << "LuoHao 2025/7/23" << endl;
            cout << "-------------------------------------" << endl;
            cout << "press any key to exit..." << endl;
            cin.get();
            break;
        } else {
            cout << "InValid Choice!" << endl;
        }
        choice.clear();
    }
    return "LuoHao 2025/7/23";
}

//-------------------------------------------------------------------------------------------------------------------
//【函数名称】            View::ShowImportNetwork
//【函数功能】            显示导入模型界面
//【参数】                无
//【返回值】              string “ ”
//【开发者及日期】        罗昊 2025/7/29
//【更改记录】            无
//-------------------------------------------------------------------------------------------------------------------
string View::ShowImportNetwork() const{
    //获取控制器实例指针
    shared_ptr<Controller> controller = Controller::GetInstance();
    //用户键入的选择
    string choice;
    //循环显示菜单，直到用户键入预期选择
    while (choice != "1" && choice != "2") {
        cout << "-------------------------------------" << endl;
        cout << "Please choose from the following options:" << endl;
        cout << "1. Import Network from file" << endl;
        cout << "2. Return to previous Menu" << endl;
        cout << "Your Choice (1/2):";
        //读取用户的选择
        getline(cin, choice);
        //根据用户的选择调用不同的函数
        if (choice == "1") {
            cout << "Plesase enter the file name: ";
            string FileName;
            getline(cin, FileName);
            RES res = controller->ImportNetwork(FileName);
            if (res != RES::SUCCESS) {
                cout << controller->ResStr[static_cast<int>(res)] << endl;
                cout << "Please try again." << endl;
            }
            else {
                cout << "File: " << FileName << " has been imported successfully. " << endl << "Back to previous Menu" << endl;
                break;
            }
        }
        else if (choice == "2") {
            break;
        }
        else {
            cout << "InValid Choice!" << endl;
        }
        choice.clear();
    }
    return "";
}

//-------------------------------------------------------------------------------------------------------------------
//【函数名称】            View::ShowExportNetwork
//【函数功能】            显示导出模型界面
//【参数】                无
//【返回值】              string “ ”
//【开发者及日期】        罗昊 2025/7/29
//【更改记录】            无
//-------------------------------------------------------------------------------------------------------------------
string View::ShowExportNetwork() const{
    //获取控制器实例指针
    shared_ptr<Controller> controller = Controller::GetInstance();
    //用户键入的选择
    string choice;
    //循环显示菜单，直到用户键入预期选择
    while (choice != "1" && choice != "2") {
        cout << "-------------------------------------" << endl;
        cout << "Please choose from the following options:" << endl;
        cout << "1. Export Network to file" << endl;
        cout << "2. Return to previous Menu" << endl;
        cout << "Your Choice (1/2):";
        //读取用户的选择
        getline(cin, choice);
        //根据用户的选择调用不同的函数
        if (choice == "1") {
            cout << "Please enter the file name: ";
            string FileName;
            getline(cin, FileName);
            RES res = controller->ExportNetwork(FileName);
            if (res != RES::SUCCESS) {
                cout << controller->ResStr[static_cast<int>(res)] << endl;
                cout << "Please try again." << endl;
            }
            else {
                cout << "Network has been exported successfully to " << FileName << endl << "Back to previous Menu" << endl;
                break;
            }
        }
        else if (choice == "2") {
            break;
        }
        else {
            cout << "Invalid choice!" << endl;
        }
        choice.clear();
    }
    return "";
}

//-------------------------------------------------------------------------------------------------------------------
//【函数名称】            View::ShowEditNetwork
//【函数功能】            显示编辑模型界面
//【参数】                无
//【返回值】              string “ ”
//【开发者及日期】        罗昊 2025/7/29
//【更改记录】            无
//-------------------------------------------------------------------------------------------------------------------
string View::ShowEditNetwork() const{
    //获取控制器实例指针
    shared_ptr<Controller> controller = Controller::GetInstance();
    //用户键入的选择
    string choice;
    //循环显示菜单，直到用户键入预期选择
    while (choice != "1" && choice != "2" && choice != "3" && choice != "4" && choice != "5") {
        cout << "-------------------------------------" << endl;
        cout << "Please choose from the following options:" << endl;
        cout << "1. Add Layer" << endl;
        cout << "2. Remove Elements" << endl;
        cout << "3. Set Bias in Neuron" << endl;
        cout << "4. Connect Neurons" << endl;
        cout << "5. Return to previous Menu." << endl;
        cout << "Your Choice (1/2/3/4/5): ";
        //读取用户的选择
        getline(cin, choice);

        //根据用户的选择调用不同的函数
        if (choice == "1") {
            cout << ShowAddLayer() << endl;
        } else if (choice == "2") {
            cout << ShowRemove() << endl;
        } else if (choice == "3") {
            cout << ShowSetBias() << endl;
        } else if (choice == "4") {
            cout << ShowConnectNeurons() << endl;
        } else if (choice == "5") {
            break;
        } else {
            cout << "InValid Choice!" << endl;
        }
        choice.clear();
    }
    return "";
}

//-------------------------------------------------------------------------------------------------------------------
//【函数名称】            View::ShowAddLayer
//【函数功能】            显示添加层界面
//【参数】                无
//【返回值】              string “ ”
//【开发者及日期】        罗昊 2025/7/29
//【更改记录】            无
//-------------------------------------------------------------------------------------------------------------------
string View::ShowAddLayer() const{
    //获取控制器实例指针
    shared_ptr<Controller> controller = Controller::GetInstance();
    //用户键入的选择
    string choice;
    //循环显示菜单，直到用户键入预期选择
    while (choice != "1" && choice != "2") {
        cout << "-------------------------------------" << endl;
        cout << "Please choose from the following options:" << endl;
        cout << "1. Add Layer" << endl;
        cout << "2. Return to previous Menu." << endl;
        cout << "Your Choice (1/2): ";
        //读取用户的选择
        getline(cin, choice);

        //根据用户的选择调用不同的函数
        if (choice == "1") {
            cout << "---Adding Layer---" << endl;
            RES res = controller->AddLayer();
            if (res != RES::SUCCESS) {
                cout << controller->ResStr[static_cast<int>(res)] << endl;
                cout << "Please try again." << endl;
            } else {
                cout << "Layer has been added successfully!" << endl << "Back to previous Menu." << endl;
                break;
            }
        } else if (choice == "2") {
            break;
        } else {
            cout << "InValid Choice!" << endl;
        }
        choice.clear();
    }
    return "";
}

//-------------------------------------------------------------------------------------------------------------------
//【函数名称】            View::ShowRemove
//【函数功能】            显示删除构成元素界面
//【参数】                无
//【返回值】              string “ ”
//【开发者及日期】        罗昊 2025/7/29
//【更改记录】            无
//-------------------------------------------------------------------------------------------------------------------
string View::ShowRemove() const{
    //获取控制器实例指针
    shared_ptr<Controller> controller = Controller::GetInstance();
    //用户键入的选择
    string choice;
    //循环显示菜单，直到用户键入预期选择
    while(choice != "1" && choice != "2" && choice != "3") {
        cout << "-------------------------------------" << endl;
        cout << "Please choose from the following options:" << endl;
        cout << "1. Remove Layer By Index" << endl;
        cout << "2. Remove Neuron By Index" << endl;
        cout << "3. Return to previous Menu" << endl;
        cout << "Your Choice (1/2/3): ";
        //读取用户的选择
        getline(cin, choice);

        //根据用户的选择进行不同处理
        if (choice == "1") {
            cout << "---Removing Layer---" << endl;
            size_t Index_1;
            LayerInfoList InfoList;
            controller->ListLayers(InfoList);
            if (InfoList.size() == 0) {
                cout << "No Layers in Network" << endl;
                return "";
            }
            cout << "Layer Index(0~" << InfoList.size() - 1 << "): " << endl;
            cin >> Index_1;
            cin.get();
            RES Res = controller->RemoveLayer(Index_1);
            if (Res != RES::SUCCESS) {
                cout << controller->ResStr[static_cast<int>(Res)] << endl;
                cout << "Please try again." << endl;
            }
            else {
                cout << "Layer[" << Index_1 << "] has been removed successfully!" << endl << "Back to previous Menu." << endl;
                break;
            }
        }
        else if (choice == "2") {
            cout << "---Removing Neuron---" << endl;
            size_t Index_2;
            NetworkInfo Info;
            controller->ListNetworkInfo(Info);
            if (Info.NeuronNum == 0) {
                cout << "No Neuron in Network" << endl;
                return "";
            }
            cout << "Neuron Index(0~" << Info.NeuronNum - 1 << "): " << endl;
            cin >> Index_2;
            cin.get();
            RES Res = controller->RemoveNeuron(Index_2);
            if (Res != RES::SUCCESS) {
                cout << controller->ResStr[static_cast<int>(Res)] << endl;
                cout << "Please try again!" << endl;
            }
            else {
                cout << "Neuron[" << Index_2 << "] has been removed successfully." << endl << "Back to previous Menu." << endl;
                break;
            }
        }
        else if (choice == "3") {
            break;
        }
        else {
            cout << "InValid Choice!" << endl;
        }
        choice.clear();
    }
    return "";
}

//-------------------------------------------------------------------------------------------------------------------
//【函数名称】            View::ShowSetBias
//【函数功能】            显示偏置修改界面
//【参数】                无
//【返回值】              string “ ”
//【开发者及日期】        罗昊 2025/7/29
//【更改记录】            无
//-------------------------------------------------------------------------------------------------------------------
string View::ShowSetBias() const{
    //获取控制器实例指针
    shared_ptr<Controller> controller = Controller::GetInstance();
    //用户键入的选择
    string choice;
    //循环显示菜单，直到用户键入预期选择
    while (choice != "1" && choice != "2") {
        cout << "-------------------------------------" << endl;
        cout << "Please choose from the following options:" << endl;
        cout << "1. Set Bias" << endl;
        cout << "2. Return to previous Menu" << endl;
        cout << "Your Choice (1/2): ";
        //读取用户的选择
        getline(cin, choice);

        //根据用户的选择调用不同的函数
        if (choice == "1") {
            cout << "---Setting Bias In Neuron---" << endl;
            size_t Index;
            double Bias;
            NetworkInfo Info;
            controller->ListNetworkInfo(Info);
            if (Info.NeuronNum == 0) {
                cout << "No Neuron in Network" << endl;
                return "";
            }
            cout << "Neuron Index(0~" << Info.NeuronNum - 1 << "): ";
            cin >> Index;
            cin.get();
            cout << "Please input a Bias for the Neuron[" << Index << "]: ";
            cin >> Bias;
            cin.get();
            RES Res = controller->ModifyNeuronBias(Bias, Index);
            if (Res != RES::SUCCESS) {
                cout << controller->ResStr[static_cast<int>(Res)] << endl;
                cout << "Please try again." << endl;
            }
            else {
                cout << "Neuron[" << Index << "] : Bias has been set to " << Bias << endl << "Back to previous Menu." << endl;
                break;
            }
        }
        else if (choice == "2") {
            break;
        }
        else {
            cout << "InValid Choice!" << endl;
        }
        choice.clear();
    }
    return "";
}

//-------------------------------------------------------------------------------------------------------------------
//【函数名称】            View::ShowConnectNeurons
//【函数功能】            显示连接指定神经元界面
//【参数】                无
//【返回值】              string “ ”
//【开发者及日期】        罗昊 2025/7/29
//【更改记录】            无
//-------------------------------------------------------------------------------------------------------------------
string View::ShowConnectNeurons() const{
    //获取控制器实例指针
    shared_ptr<Controller> controller = Controller::GetInstance();
    //用户键入的选择
    string choice;
    //循环显示菜单，直到用户键入预期选择
    while (choice != "1" && choice != "2") {
        cout << "-------------------------------------" << endl;
        cout << "Please choose from the following options:" << endl;
        cout << "1. Connect Neurons" << endl;
        cout << "2. Return to previous Menu" << endl;
        cout << "Your Choice (1/2): ";
        //读取用户的选择
        getline(cin, choice);

        //根据用户的选择调用不同的函数
        if (choice == "1") {
            cout << "---Connecting Neurons---" << endl;
            size_t Index_1, Index_2;
            NetworkInfo Info;
            controller->ListNetworkInfo(Info);
            if (Info.NeuronNum < 2) {
                cout << "Insufficient Number of Neurons in Network" << endl;
                return "";
            }
            cout << "Neuron Index (0~" << Info.NeuronNum - 1 << "):" << endl;
            cout << "The First Index: ";
            cin >> Index_1;
            cin.get();
            cout << "The Second Index: ";
            cin >> Index_2;
            cin.get();
            RES Res = controller->ConnectNeurons(Index_1, Index_2);
            if (Res != RES::SUCCESS) {
                cout << controller->ResStr[static_cast<int>(Res)] << endl;
                cout << "Please try again." << endl;
            }
            else {
                cout << "Neuron[" << Index_1 << "] has been connected with Neuron[" << Index_2 << "]" << endl << "Back to previous Menu." << endl;
                break;
            }
        }
        else if (choice == "2") {
            break;
        }
        else {
            cout << "InValid Choice!" << endl;
        }
        choice.clear();
    }
    return "";
}

//-------------------------------------------------------------------------------------------------------------------
//【函数名称】            View::ShowListInfo
//【函数功能】            显示模型信息
//【参数】                无
//【返回值】              string “ ”
//【开发者及日期】        罗昊 2025/7/29
//【更改记录】            无
//-------------------------------------------------------------------------------------------------------------------
string View::ShowListInfo() const{
    //获取控制器实例指针
    shared_ptr<Controller> controller = Controller::GetInstance();
    //用户键入的选择
    string choice;
    //循环显示菜单，直到用户键入预期选择
     while (choice != "1" && choice != "2" && choice != "3"
        && choice != "4" && choice != "5") {
        cout << "-------------------------------------" << endl;
        cout << "Please choose from the following options:" << endl;
        cout << "1. List Network Info" << endl;
        cout << "2. List All Layers" << endl;
        cout << "3. List Neurons in Layer by Index" << endl;
        cout << "4. List Synapses of Neuron by Index" << endl;
        cout << "5. Return to previous Menu" << endl;
        cout << "Your Choice (1/2/3/4/5): ";
        //读取用户的选择
        getline(cin, choice);

        //根据用户的选择调用不同的函数
        if (choice == "1") {
            cout << "---Listing Network Info---" << endl;
            NetworkInfo Info;
            RES Res = controller->ListNetworkInfo(Info);
            if (Res != RES::SUCCESS) {
                cout << controller->ResStr[static_cast<int>(Res)] << endl;
                cout << "Please try again." << endl;
            }
            else {
                cout << "NetWork Info: " << endl;
                cout << "Name: " << Info.Name << endl;
                cout << "LayerNum: " << Info.LayerNum << endl;
                cout << "NeuronNum: " << Info.NeuronNum << endl;
                cout << "SynapseNum: " << Info.SynapseNum << endl;
                cout << "Back to previous Manu." << endl;
                break; 
            }
        }
        else if (choice == "2") {
            cout << "---Listing All Layers---" << endl;
            LayerInfoList InfoList;
            RES Res = controller->ListLayers(InfoList);
            if (Res != RES::SUCCESS) {
                cout << controller->ResStr[static_cast<int>(Res)] << endl;
                cout << "Please try again." << endl; 
            }
            else {
                cout << "All Layers Info: " << endl;
                for (size_t i = 0; i < InfoList.size(); i++) {
                    cout << "Layer[" << i << "]: " << endl;
                    cout << "The Number of Neuron: " << InfoList[i].NeuronNum << endl;
                    cout << "Neurons: " << endl;
                    for (size_t j = 0; j < InfoList[i].NeuronNum; j++) {
                        cout << "Neuron[" << InfoList[i].NeuronIndex[j] << "]  ";
                    }
                    cout << endl;
                    cout << "-------------------------------------" << endl;
                }
                cout << "Back to previous Menu." << endl;
                break;
            }
        }
        else if (choice == "3") {
            cout << "---Listing Neurons in Layer by Index---" << endl;
            size_t Index;
            NeuronInfoList InfoList;
            LayerInfoList LInfoList;
            controller->ListLayers(LInfoList);//没有返回值
            if (LInfoList.size() == 0) {
                cout << "No Layer in Network" << endl;
                return "";
            }
            cout << "Layer Index (0~" << LInfoList.size() - 1 << "): ";
            cin >> Index;
            cin.get();
            RES Res = controller->ListLayerNeurons(InfoList, Index);
            if (Res != RES::SUCCESS) {
                cout << controller->ResStr[static_cast<int>(Res)] << endl;
                cout << "Please try again." << endl;
            }
            else {
                cout << "Layer[" << Index << "]: " << endl;
                for (size_t i = 0; i < InfoList.size(); i++) {
                    cout << "Neuron[" << InfoList[i].SelfIndex << "]--" << InfoList[i].Bias << "  ";
                }
                cout << endl;
                cout << "-------------------------------------" << endl;
                cout << "Back to previous Manu." << endl;
                break;
            }
        }
        else if (choice == "4") {
            cout << "---Listing Synapses of Neuron by Index---" << endl;
            size_t Index;
            SynapseInfoList InfoList;
            NetworkInfo Info;
            controller->ListNetworkInfo(Info);
            if (Info.NeuronNum == 0) {
                cout << "No Neurons in Network" << endl;
                return "";
            }
            cout << "Neuron Index(0~" << Info.NeuronNum - 1 << "): ";
            cin >> Index;
            cin.get();
            RES Res = controller->ListNeuronSynapses(InfoList, Index);
            if (Res != RES::SUCCESS) {
                cout << controller->ResStr[static_cast<int>(Res)] << endl;
                cout << "Please try again." << endl;
            }
            else {
                cout << "Neuron[" << Index << "]: " << endl;
                for (auto& synapse : InfoList) {//size_t i = 0; i < Info.NeuronNum; i++
                    cout << "Syanpse[" << synapse.SelfIndex << "]: " << "from Neuron[" << synapse.InputIndex << "] to Neuron[" << synapse.OutputIndex << "]  Weight: " << synapse.Weight << endl;
                }
                cout << "-------------------------------------" << endl;
                cout << "Back to previous Manu." << endl;
                break;
            }
        }
        else if (choice == "5") {
            break;
        }
        else {
            cout << "InValid Choice!" << endl;
        }
        choice.clear();
    }
    return "";
}

//-------------------------------------------------------------------------------------------------------------------
//【函数名称】            View::ShowIsValid
//【函数功能】            显示人工神经网络模型验证界面
//【参数】                无
//【返回值】              string “ ”
//【开发者及日期】        罗昊 2025/7/29
//【更改记录】            无
//-------------------------------------------------------------------------------------------------------------------
string View::ShowIsValid() const{
    //获取控制器实例指针
    shared_ptr<Controller> controller = Controller::GetInstance();
    //用户键入的选择
    string choice;
    //循环显示菜单，直到用户键入预期选择
    while (choice != "1" && choice != "2") {
        cout << "-------------------------------------" << endl;
        cout << "Please choose from the following options:" << endl;
        cout << "1. Verify the Rationality" << endl;
        cout << "2. Return to previous Menu" << endl;
        cout << "Your Choice (1/2): ";
        //读取用户的选择
        getline(cin, choice);
        //根据用户的选择调用不同的函数
        if (choice == "1") {
            cout << "---Verifying the Rationality---" << endl;
            NetworkInfo Info;
            controller->ListNetworkInfo(Info);
            RES Res = controller->IsValid();
            if (Res != RES::VALID) {
                cout << controller->ResStr[static_cast<int>(Res)] << endl;
                cout << "Please checkout the Network!" << endl << "Back to previous Menu." << endl;
                break;
            }
            else {
                cout << "Network: " << Info.Name << " is Valid!" << endl << "Back to previous Menu." << endl;
                break;
            }
        }
        else if (choice == "2") {
            break;
        }
        else {
            cout << "InValid Choice!" << endl;
        }
        choice.clear();
    }
    return "";
}

//-------------------------------------------------------------------------------------------------------------------
//【函数名称】            View::ShowRunning
//【函数功能】            显示人工神经网络推理运行界面
//【参数】                无
//【返回值】              string “ ”
//【开发者及日期】        罗昊 2025/7/29
//【更改记录】            无
//-------------------------------------------------------------------------------------------------------------------
string View::ShowRunning() const{
    //获取控制器实例指针
    shared_ptr<Controller> controller = Controller::GetInstance();
    //用户键入的选择
    string choice;
    //循环显示菜单，直到用户键入预期选择
    while (choice != "1" && choice != "2") {
        cout << "-------------------------------------" << endl;
        cout << "Please choose from the following options:" << endl;
        cout << "1. Run the Neural Network" << endl;
        cout << "2. Return to previous Menu" << endl;
        cout << "Your Choice (1/2): ";
        //读取用户的选择
        getline(cin, choice);
        //根据用户的选择调用不同的函数
        if (choice == "1") {
            cout << "---Running the Neural Network---" << endl;
            RES res = controller->IsValid();
            if (res != RES::VALID) {
                cout << controller->ResStr[static_cast<int>(res)] << endl;
                cout << "Please checkout the Network!" << endl << "Back to previous Menu." << endl;
                break;
            }
            double TempInput;
            vector<double> InputInfo;
            vector<double> OutputInfo;
            LayerInfoList InfoList;
            controller->ListLayers(InfoList);
            cout << "Please input data: " << InfoList[0].NeuronNum << " <double>" << endl;
            for (size_t i = 0; i < InfoList[0].NeuronNum; i++) {
                cout << i << " : ";
                cin >> TempInput;
                cin.get();
                InputInfo.push_back(TempInput);
            }//接受用户输入
            cout << "-------------------------------------" << endl;
            RES Res = controller->RunNetwork(InputInfo, OutputInfo);
            if (Res != RES::SUCCESS) {
                cout << controller->ResStr[static_cast<int>(Res)] << endl;
                cout << "Please try again." << endl;
            }
            else {
                cout << "The Output:" << OutputInfo.size() << " <double> " << endl;
                for (auto& dinfo : OutputInfo) {
                    cout << dinfo << "  ";
                }
                cout << endl;
                break;
            }
        }
        else if (choice == "2") {
            break;
        }
        else {
            cout << "InValid Choice!" << endl;
        }
        choice.clear();
    }
    return "";
}