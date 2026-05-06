#!/usr/bin/env python3
# -*- coding: utf-8 -*-
import re

# 读取文件
with open('OperatorsModel.vcxproj', 'r', encoding='utf-8') as f:
    content = f.read()

# 替换 ClInclude 为 CustomBuild 并添加 moc 规则
old_str = r'    <ClInclude Include="OperatorsMeshGeneratorSelectManager.h" />'

new_str = r'''    <CustomBuild Include="OperatorsMeshGeneratorSelectManager.h">
      <AdditionalInputs Condition="'$(Configuration)|$(Platform)'=='Release|x64'">OperatorsMeshGeneratorSelectManager.h;..\generate\OperatorsModel\release\moc\moc_predefs.h;C:\Qt\Qt5.14.2\5.14.2\msvc2017_64\bin\moc.exe;%(AdditionalInputs)</AdditionalInputs>
      <Command Condition="'$(Configuration)|$(Platform)'=='Release|x64'">C:\Qt\Qt5.14.2\5.14.2\msvc2017_64\bin\moc.exe  -DUNICODE -D_UNICODE -DWIN32 -D_ENABLE_EXTENDED_ALIGNED_STORAGE -DWIN64 -DOperatorsModel_API -DNDEBUG -DQT_NO_DEBUG -DQT_WIDGETS_LIB -DQT_GUI_LIB -DQT_CORE_LIB --compiler-flavor=msvc --include C:/FastCAE/APPFlow/generate/OperatorsModel/release/moc/moc_predefs.h -IC:/Qt/Qt5.14.2/5.14.2/msvc2017_64/mkspecs/win32-msvc -IC:/FastCAE/APPFlow/OperatorsModel -IC:/FastCAE/APPFlow/OperatorsModel -IC:/FastCAE/APPFlow -IC:/FastCAE -IC:/FastCAE/APPFlow/Tools/Win64/SARibbon/include/SARibbon-2.0.1 -IC:/Qt/Qt5.14.2/5.14.2/msvc2017_64/include -IC:/Qt/Qt5.14.2/5.14.2/msvc2017_64/include/QtWidgets -IC:/Qt/Qt5.14.2/5.14.2/msvc2017_64/include/QtGui -IC:/Qt/Qt5.14.2/5.14.2/msvc2017_64/include/QtANGLE -IC:/Qt/Qt5.14.2/5.14.2/msvc2017_64/include/QtCore -I"C:\Program Files (x86)\Microsoft Visual Studio\2017\Community\VC\Tools\MSVC\14.16.27023\ATLMFC\include" -I"C:\Program Files (x86)\Microsoft Visual Studio\2017\Community\VC\Tools\MSVC\14.16.27023\include" -I"C:\Program Files (x86)\Windows Kits\NETFXSDK\4.6.1\include\um" -I"C:\Program Files (x86)\Windows Kits\10\include\10.0.17763.0\ucrt" -I"C:\Program Files (x86)\Windows Kits\10\include\10.0.17763.0\shared" -I"C:\Program Files (x86)\Windows Kits\10\include\10.0.17763.0\um" -I"C:\Program Files (x86)\Windows Kits\10\include\10.0.17763.0\winrt" -I"C:\Program Files (x86)\Windows Kits\10\include\10.0.17763.0\cppwinrt" OperatorsMeshGeneratorSelectManager.h -o ..\generate\OperatorsModel\release\moc\moc_OperatorsMeshGeneratorSelectManager.cpp</Command>
      <Message Condition="'$(Configuration)|$(Platform)'=='Release|x64'">MOC OperatorsMeshGeneratorSelectManager.h</Message>
      <Outputs Condition="'$(Configuration)|$(Platform)'=='Release|x64'">..\generate\OperatorsModel\release\moc\moc_OperatorsMeshGeneratorSelectManager.cpp;%(Outputs)</Outputs>
      <AdditionalInputs Condition="'$(Configuration)|$(Platform)'=='Debug|x64'">OperatorsMeshGeneratorSelectManager.h;..\generate\OperatorsModel\debug\moc\moc_predefs.h;C:\Qt\Qt5.14.2\5.14.2\msvc2017_64\bin\moc.exe;%(AdditionalInputs)</AdditionalInputs>
      <Command Condition="'$(Configuration)|$(Platform)'=='Debug|x64'">C:\Qt\Qt5.14.2\5.14.2\msvc2017_64\bin\moc.exe  -DUNICODE -D_UNICODE -DWIN32 -D_ENABLE_EXTENDED_ALIGNED_STORAGE -DWIN64 -DOperatorsModel_API -DQT_WIDGETS_LIB -DQT_GUI_LIB -DQT_CORE_LIB --compiler-flavor=msvc --include C:/FastCAE/APPFlow/generate/OperatorsModel/debug/moc/moc_predefs.h -IC:/Qt/Qt5.14.2/5.14.2/msvc2017_64/mkspecs/win32-msvc -IC:/FastCAE/APPFlow/OperatorsModel -IC:/FastCAE/APPFlow/OperatorsModel -IC:/FastCAE/APPFlow -IC:/FastCAE -IC:/FastCAE/APPFlow/Tools/Win64/SARibbon/include/SARibbon-2.0.1 -IC:/Qt/Qt5.14.2/5.14.2/msvc2017_64/include -IC:/Qt/Qt5.14.2/5.14.2/msvc2017_64/include/QtWidgets -IC:/Qt/Qt5.14.2/5.14.2/msvc2017_64/include/QtGui -IC:/Qt/Qt5.14.2/5.14.2/msvc2017_64/include/QtANGLE -IC:/Qt/Qt5.14.2/5.14.2/msvc2017_64/include/QtCore -I"C:\Program Files (x86)\Microsoft Visual Studio\2017\Community\VC\Tools\MSVC\14.16.27023\ATLMFC\include" -I"C:\Program Files (x86)\Microsoft Visual Studio\2017\Community\VC\Tools\MSVC\14.16.27023\include" -I"C:\Program Files (x86)\Windows Kits\NETFXSDK\4.6.1\include\um" -I"C:\Program Files (x86)\Windows Kits\10\include\10.0.17763.0\ucrt" -I"C:\Program Files (x86)\Windows Kits\10\include\10.0.17763.0\shared" -I"C:\Program Files (x86)\Windows Kits\10\include\10.0.17763.0\um" -I"C:\Program Files (x86)\Windows Kits\10\include\10.0.17763.0\winrt" -I"C:\Program Files (x86)\Windows Kits\10\include\10.0.17763.0\cppwinrt" OperatorsMeshGeneratorSelectManager.h -o ..\generate\OperatorsModel\debug\moc\moc_OperatorsMeshGeneratorSelectManager.cpp</Command>
      <Message Condition="'$(Configuration)|$(Platform)'=='Debug|x64'">MOC OperatorsMeshGeneratorSelectManager.h</Message>
      <Outputs Condition="'$(Configuration)|$(Platform)'=='Debug|x64'">..\generate\OperatorsModel\debug\moc\moc_OperatorsMeshGeneratorSelectManager.cpp;%(Outputs)</Outputs>
    </CustomBuild>'''

if old_str in content:
    content = content.replace(old_str, new_str)
    print("成功替换 OperatorsMeshGeneratorSelectManager.h 的包含方式")
else:
    print("未找到 OperatorsMeshGeneratorSelectManager.h 的 ClInclude 条目")

# 还需要添加 moc 生成的 cpp 文件到 ClCompile 中
# 在 </ItemGroup> 之前添加 moc 文件
old_clcompile_end = r'    <ClCompile Include="OpersModelInterface.cpp" />\n  </ItemGroup>'

new_clcompile_end = r'''    <ClCompile Include="OpersModelInterface.cpp" />
    <ClCompile Include="..\generate\OperatorsModel\debug\moc\moc_OperatorsMeshGeneratorSelectManager.cpp">
      <ExcludedFromBuild Condition="'$(Configuration)|$(Platform)'=='Release|x64'">true</ExcludedFromBuild>
    </ClCompile>
    <ClCompile Include="..\generate\OperatorsModel\release\moc\moc_OperatorsMeshGeneratorSelectManager.cpp">
      <ExcludedFromBuild Condition="'$(Configuration)|$(Platform)'=='Debug|x64'">true</ExcludedFromBuild>
    </ClCompile>
  </ItemGroup>'''

if old_clcompile_end in content:
    content = content.replace(old_clcompile_end, new_clcompile_end)
    print("成功添加 moc 文件到 ClCompile")
else:
    print("未找到 ClCompile 结束标记")

# 写回文件
with open('OperatorsModel.vcxproj', 'w', encoding='utf-8') as f:
    f.write(content)

print("文件修改完成")
