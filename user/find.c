#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fs.h"
#include "user/user.h"

/*
 * 返回路径最后一部分的名字。
 * 例如：
 *   "./a/target" -> "target"
 *   "./b"        -> "b"
 */
static char *base_name(char *path) {
  char *p;

  p = path + strlen(path);

  while (p > path && *(p - 1) != '/') p--;

  return p;
}

static void find(char *path, char *target) {
  char buf[512];
  char *p;

  int fd;

  struct dirent de;
  struct stat st;

  // 打开当前路径。
  if ((fd = open(path, 0)) < 0) {
    fprintf(2, "find: cannot open %s\n", path);
    return;
  }

  // 获得当前路径对应对象的信息。
  if (fstat(fd, &st) < 0) {
    fprintf(2, "find: cannot stat %s\n", path);
    close(fd);
    return;
  }

  /*
   * 无论它是文件还是目录，
   * 先判断它自己的名字是否匹配。
   */
  if (strcmp(base_name(path), target) == 0) {
    printf("%s\n", path);
  }

  /*
   * 只有目录才需要继续向下递归。
   */
  if (st.type == T_DIR) {
    /*
     * 防止拼接新路径后超出 buf。
     */
    if (strlen(path) + 1 + DIRSIZ + 1 > sizeof(buf)) {
      fprintf(2, "find: path too long\n");
      close(fd);
      return;
    }

    strcpy(buf, path);

    p = buf + strlen(buf);

    /*
     * 例如：
     *
     *   "./a"
     *
     * 先变成：
     *
     *   "./a/"
     *
     * 后面再接目录项名字。
     */
    *p++ = '/';

    /*
     * 每次从目录中读取一个 struct dirent。
     */
    while (read(fd, &de, sizeof(de)) == sizeof(de)) {
      /*
       * inum == 0 表示这个目录项没有被使用。
       */
      if (de.inum == 0) continue;

      /*
       * 把目录项名字拼到路径后面。
       */
      memmove(p, de.name, DIRSIZ);

      /*
       * xv6 的目录项名字是固定长度，
       * 所以手动补 '\0'。
       */
      p[DIRSIZ] = 0;

      /*
       * "."  是当前目录
       * ".." 是父目录
       *
       * 不跳过会无限递归。
       */
      if (strcmp(p, ".") == 0 || strcmp(p, "..") == 0) {
        continue;
      }

      /*
       * 递归处理这个目录项。
       *
       * 如果是普通文件：
       *   find() 会检查名称然后结束。
       *
       * 如果是目录：
       *   find() 会继续进入下一层。
       */
      find(buf, target);
    }
  }

  /*
   * 每层递归结束都必须关闭自己的 fd。
   */
  close(fd);
}

int main(int argc, char *argv[]) {
  if (argc != 3) {
    fprintf(2, "usage: find <path> <name>\n");
    exit(1);
  }

  find(argv[1], argv[2]);

  exit(0);
}