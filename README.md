#Adilette

## Installation pour CLion et PlatformIO
- GIT clone
- Depuis _CLion/Terminal_ executer _platformio init --ide clion --board lolin_d32_pro -O framework=arduino_
- Dans _.idea/workspace.xml_ ajuster CMakeSettings à PROFILE_NAME="lolin_d32_pro" CONFIG_NAME="lolin_d32_pro"
```xhtml
  <component name="CMakeSettings">
    <configurations>
      <configuration PROFILE_NAME="lolin_d32_pro" CONFIG_NAME="lolin_d32_pro" />
    </configurations>
  </component>
```
- Toujours dans _.idea/workspace.xml_ ajuster Z_DUMMY_TARGET à CONFIG_NAME="lolin_d32_pro"
```xhtml
    <configuration name="Z_DUMMY_TARGET" type="CMakeRunConfiguration" factoryName="Application" PASS_PARENT_ENVS_2="true" PROJECT_NAME="adilette" TARGET_NAME="Z_DUMMY_TARGET" CONFIG_NAME="lolin_d32_pro" RUN_TARGET_PROJECT_NAME="adilette" RUN_TARGET_NAME="Z_DUMMY_TARGET">
      <method v="2">
        <option name="com.jetbrains.cidr.execution.CidrBuildBeforeRunTaskProvider$BuildBeforeRunTask" enabled="true" />
      </method>
    </configuration>
```
- Créer les configurations _PlatformIO Upload_ et _PlatformIO Debug_ selon https://docs.platformio.org/en/latest/integration/ide/clion.html#build-upload