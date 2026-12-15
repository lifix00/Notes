# makefile

## 自动变量

- `$@` 目标文件名
- `$<` 第一个依赖
- `$^` 全部依赖去重，`$+` 全部依赖保留重复
- `$?` 比目标更新的依赖
- `$*` 目标主干，（% 匹配的部分，例如 `build/foo.o` -> foo）
- `$|` order-only 依赖 （| 后面那些）
- `$%` 归档成员（`lib.a(member.o)` 的 member）
- `$(@D)` / `$(@F)` 目标的目录 / 文件名，同理 `$(<D)` `$(<F)`

```makefile
build/%.o: src/%.c include/foo.h
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@   # $@=build/foo.o  $<=src/foo.c  $(@D)=build
```

