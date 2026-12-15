# vllm部署初尝试

本次笔记来自于 [[EP00] 大模型部署，工业界岗位介绍，手把手教开源](https://www.bilibili.com/video/BV1RbQgYsEnK/?spm_id_from=333.1007.top_right_bar_window_history.content.click&vd_source=128875c184b4f71480beab02f3693a86)

本次直播讲解了关于模型部署的一些知识和工业实践。

## 如何快速部署大模型
1. 准备一个GPU或者NPU
2. 选择要部署的模型
3. 使用vllm 来server这个模型提过服务
4. 使用open UI来实现聊天窗口开始对话。

### 2. 模型选择和显存要求

***整个模型推理过程中，哪些方面需要占用显存***
#### 模型本身的参数占用显存
Qwen-32b: 代表了模型参数的个数，billion = `10**9`。而在数据领域 Giga = `10**9`，而大多数模型的一个参数使用 FP16 或者 BF16来表示，占用2个Byte。所以一个简单公式：
> xB = 2xGib 大小的显存

为了让模型跑起来必须大于这个显存，除非做量化，例如INT8到每个参数占用1 Byte。

#### KV Cache 占用显存

KV Cache用来存储模型推理过程中的中间结果。可以使用kv cache size 计算的小工具来计算到底需要多少 cache size :
> [kv cache size calculator](https://docs.lmcache.ai/zh_CN/getting_started/kv_cache_calculator.html)

部署的经验：模型的参数量不要占用超过设备显存的 2/3

### 3. 使用vllm快速部署一个千问模型
1. 找千问模型，将模型下载下来。
2. 使用vllm启动部署
3. 测试部署
4. 使用open webui的来使用模型

#### 英伟达3090 24G部署尝试
部署命令

```bash
CUDA_VISIBLE_DEVICES=1 VLLM_USE_FLASHINFER_SAMPLER=0 uv run vllm serve /home/dell/lah/project/qwen-deploy/models/Qwen/Qwen3-4B-AWQ   --quantization awq   --port 8000   --gpu-memory-utilization 0.9   --max-model-len 8192 --served-model-name qwen3-4b --enable-auto-tool-choice --tool-call-parser hermes
```
经过我的实验：
- `gpu-memory-utilization` ：这个参数会指定GPU的多少显存占用给vllm，相当于预先分配这么多比例的显存占着。
- `max-model-len` ：规定整个对话的token上限，超过这个上限vllm会截断，拒绝生成新的token。

后面两个选项是和OpenAI的模型API相关的，例如`chat-completion` API。应该是用于解析消息中的工具调用的

