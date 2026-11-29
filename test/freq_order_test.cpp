/**
 * FreqOrder 测试：HOME 指到临时目录，验证 adjustFreq / apply / 持久化 / 分文件。
 */

#include <ftw.h>
#include <sys/stat.h>
#include <unistd.h>

#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>

#include "freqorder.h"

namespace
{

int g_failed = 0;

#define EXPECT(cond)                                                                                                             \
    do                                                                                                                           \
    {                                                                                                                            \
        if (!(cond))                                                                                                             \
        {                                                                                                                        \
            ++g_failed;                                                                                                          \
            std::cerr << "FAIL: " << __FILE__ << ":" << __LINE__ << " " << #cond << std::endl;                                   \
        }                                                                                                                        \
    } while (0)

int removeEntry(const char *path, const struct stat * /*sb*/, int typeflag, struct FTW * /*ftwbuf*/)
{
    if (typeflag == FTW_DP)
    {
        return ::rmdir(path);
    }
    return ::remove(path);
}

void removeRecursively(const std::string &path)
{
    ::nftw(path.c_str(), removeEntry, 16, FTW_DEPTH | FTW_PHYS);
}

bool makeDirs(const std::string &path)
{
    std::string acc;
    for (std::size_t i = 0; i < path.size(); ++i)
    {
        const char ch = path[i];
        if (ch == '/' && !acc.empty())
        {
            if (::mkdir(acc.c_str(), 0755) != 0 && errno != EEXIST)
            {
                return false;
            }
        }
        acc.push_back(ch);
    }
    if (!acc.empty() && ::mkdir(acc.c_str(), 0755) != 0 && errno != EEXIST)
    {
        return false;
    }
    return true;
}

} // namespace

int main()
{
    char tmpl[] = "/tmp/freewb-freq-XXXXXX";
    char *dir = ::mkdtemp(tmpl);
    if (dir == nullptr)
    {
        std::cerr << "mkdtemp failed\n";
        return 1;
    }
    const std::string home = dir;
    const std::string dataDir = home + "/.local/freewb/data";
    if (!makeDirs(dataDir))
    {
        std::cerr << "mkdir failed\n";
        removeRecursively(home);
        return 1;
    }
    if (::setenv("HOME", home.c_str(), 1) != 0)
    {
        std::cerr << "setenv failed\n";
        removeRecursively(home);
        return 1;
    }

    {
        freewb::FreqOrder order("freq_order_wb.txt");

        freewb::CandidatePayload payload;
        payload.fullCodes = {"aa", "aa", "aaa", "bb"};
        payload.texts = {"工", "戈", "或", "别"};
        payload.prompts = {"1", "2", "3", "4"};

        order.adjustFreq("aa", "戈");
        order.adjustFreq("aa", "戈"); // 已在最前，应幂等
        order.adjustFreq("aa", "或");

        // 按预编辑 aa 重排整表：或/戈 提前，完整码不同的「或(aaa)」也能顶到前面
        order.applyToCandidates(payload, "aa");
        EXPECT(payload.texts.size() == 4);
        EXPECT(payload.texts[0] == "或");
        EXPECT(payload.texts[1] == "戈");
        EXPECT(payload.texts[2] == "工");
        EXPECT(payload.texts[3] == "别");
        EXPECT(payload.prompts[0] == "3");
        EXPECT(payload.fullCodes[0] == "aaa");
        EXPECT(payload.fullCodes[1] == "aa");
    }

    {
        freewb::FreqOrder reloaded("freq_order_wb.txt");
        freewb::CandidatePayload payload;
        payload.fullCodes = {"aa", "aa", "aa"};
        payload.texts = {"工", "戈", "或"};
        payload.prompts.assign(3, "");
        reloaded.applyToCandidates(payload, "aa");
        EXPECT(payload.texts[0] == "或");
        EXPECT(payload.texts[1] == "戈");
        EXPECT(payload.texts[2] == "工");
    }

    {
        freewb::FreqOrder py("freq_order_py.txt");
        freewb::CandidatePayload before;
        before.fullCodes = {"ni", "ni"};
        before.texts = {"尼", "你"};
        before.prompts.assign(2, "");
        py.applyToCandidates(before, "ni");
        EXPECT(before.texts[0] == "尼");

        py.adjustFreq("ni", "你");
        freewb::CandidatePayload payload;
        payload.fullCodes = {"ni", "ni"};
        payload.texts = {"尼", "你"};
        payload.prompts.assign(2, "");
        py.applyToCandidates(payload, "ni");
        EXPECT(payload.texts[0] == "你");
        EXPECT(payload.texts[1] == "尼");
    }

    removeRecursively(home);
    if (g_failed != 0)
    {
        std::cerr << g_failed << " assertion(s) failed\n";
        return 1;
    }
    std::cout << "freq_order_test: ok\n";
    return 0;
}
