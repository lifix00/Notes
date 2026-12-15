# GoogleTest

有三类宏：
```cpp
TEST(test_suite_name, test_name);
TEST_F(test_fixture, test_name);
TEST_P(test_suite_name, test_name);
```

- test_suite_name: 就是测试分组，代表一个测试组，里面有多个test case。
- test_name: 就是测试用例的名称，可以自由命名。
- test_fixture是测试夹具，用来写每个测试case开始前和结束都会执行的代码，需要使用类来继承testing::Test，override `SetUp()` 和 `TearDown()` 函数分别用于测试用例开始前执行，后测试用结束后执行。

TEST_P 参数化家具，没用过。

有两种断言：
```cpp
ASSERT_xx
EXPECT_xx
```
- ASSERT 是致命失败，中止当前test case 函数。
- EXPECT 是非致命失败，运行当前test case继续运行

## 测试命令

### 直接跑二进制测试  

测试生成的二进制通常位于 `./build/tests/` 下面。

以 `./build/tests/test_file_guard` 举例：

常用命令：
```bash
# 完整跑
./build/tests/test_file_guard 
# 跑某个case [套件名.用例名]
./build/tests/test_file_guard --gtest_filter=FileGuardFixture.OpenSuccess
# 跑某个test_suite
./build/tests/test_file_guard --gtest_filter="FileGuardFixture.*"
# 排除所有 Move 相关用例，跑出了它以外的所有test case
./build/tests/test_file_guard --gtest_filter="*-FileGuardFixture.Move*"

# 列出所有用例
./build/tests/test_file_guard --gtest_list_tests
# 同时运行 DISABLED_ 开头的用例
./build/tests/test_file_guard --gtest_also_run_disabled_tests
# 关闭彩色输出，方便日志复制
./build/tests/test_file_guard --gtest_color=false
```
### 压力测试

```bash
# 重复运行，失败时仍然继续
./build/tests/test_file_guard --gtest_filter=FileGuardFixture.OpenSuccess --gtest_repeat=1000
# 重复运行，失败时立即停止
./build/tests/test_file_guard --gtest_filter=FileGuardFixture.OpenSuccess --gtest_repeat=1000 --gtest_break_on_failure
```
### 随机测试

```bash
# 随机打乱测试顺序，用于发现测试之间的依赖关系
./build/tests/test_file_guard --gtest_shuffle
# 固定随机种子，复现某次失败顺序
./build/tests/test_file_guard --gtest_shuffle --gtest_random_seed=12345
```
### CTest：批量回归与失败重试

ctest 适合批量执行，--output-on-failure 会显示失败用例输出

```bash
# 跑全部测试，失败时打印输出
ctest --test-dir build --output-on-failure
ctest --test-dir build --output-on-failure -j4 # 最多4个测试程序并行
ctest --test-dir build --verbose               # 通过和失败的用例都显示输出
# 只重新跑上一轮失败的测试
ctest --test-dir build --rerun-failed --output-on-failure 
# 随机调度测试程序，找跨程序依赖
ctest --test-dir build --schedule-random
# 超时设置
ctest --test-dir build --timeout=30
```

## 调试崩溃与死锁

