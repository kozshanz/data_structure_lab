#include "include/CsvStorage.hpp"
#include "include/DynamicArray.hpp"
#include "include/HashMap.hpp"
#include "include/MaxHeap.hpp"
#include "include/MergeSort.hpp"
#include "include/MinHeap.hpp"
#include "include/Post.hpp"
#include "include/UndoRedoStack.hpp"

#include <chrono>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>

class SocialMediaSystem {
private:
    MinHeap scheduledQueue_;
    DynamicArray<Post> publishedFeed_;
    HashtagHashMap hashtagIndex_;
    long long currentClock_;
    int nextPostId_;

    const std::string scheduledFile_ = "scheduled_posts.csv";
    const std::string publishedFile_ = "published_posts.csv";

    static void clearInputStream() {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    static int readInt(const std::string& prompt) {
        int val;
        while (true) {
            std::cout << prompt;
            if (std::cin >> val) {
                clearInputStream();
                return val;
            }
            std::cout << "  [!] Invalid integer input. Please try again.\n";
            clearInputStream();
        }
    }

    static long long readLongLong(const std::string& prompt) {
        long long val;
        while (true) {
            std::cout << prompt;
            if (std::cin >> val) {
                clearInputStream();
                return val;
            }
            std::cout << "  [!] Invalid numeric input. Please try again.\n";
            clearInputStream();
        }
    }

    static std::string readLinePrompt(const std::string& prompt) {
        std::cout << prompt;
        std::string line;
        std::getline(std::cin, line);
        return trimStr(line);
    }

    static std::string truncateText(const std::string& s, size_t maxLen) {
        if (s.size() <= maxLen) {
            return s;
        }
        if (maxLen <= 3) {
            return s.substr(0, maxLen);
        }
        return s.substr(0, maxLen - 3) + "...";
    }

    void indexPostHashtags(const Post& p) {
        for (int i = 0; i < p.hashtags.size(); ++i) {
            hashtagIndex_.insertOrIncrement(p.hashtags[i], p.id);
        }
    }

    const Post* findPublishedById(int postId) const {
        for (int i = 0; i < publishedFeed_.size(); ++i) {
            if (publishedFeed_[i].id == postId) {
                return &publishedFeed_[i];
            }
        }
        return nullptr;
    }

    void printPostCard(const Post& p, const std::string& label) const {
        std::cout << "\n  --- " << label << " ---\n";
        std::cout << "  ID        : " << p.id << "\n";
        std::cout << "  Author    : " << p.author << "\n";
        std::cout << "  Timestamp : " << p.timestamp << "\n";
        std::cout << "  Engagement: " << p.engagement << "\n";
        std::cout << "  Hashtags  : " << (p.hashtags.empty() ? "(none)" : joinHashtags(p.hashtags, ", #")) << "\n";
        std::cout << "  Body      : " << p.body << "\n";
    }

    void printPostsTable(const DynamicArray<Post>& posts, const std::string& title) const {
        std::cout << "\n=== " << title << " (" << posts.size() << " posts) ===\n";
        if (posts.empty()) {
            std::cout << "  (No posts to display.)\n";
            return;
        }

        std::cout << std::left
                  << std::setw(6) << "ID"
                  << std::setw(14) << "Author"
                  << std::setw(10) << "Time"
                  << std::setw(12) << "Engage"
                  << std::setw(24) << "Hashtags"
                  << "Body\n";
        std::cout << std::string(96, '-') << "\n";

        for (int i = 0; i < posts.size(); ++i) {
            const Post& p = posts[i];
            std::string tagsStr = p.hashtags.empty() ? "-" : ("#" + joinHashtags(p.hashtags, " #"));
            std::cout << std::left
                      << std::setw(6) << p.id
                      << std::setw(14) << truncateText(p.author, 12)
                      << std::setw(10) << p.timestamp
                      << std::setw(12) << p.engagement
                      << std::setw(24) << truncateText(tagsStr, 22)
                      << truncateText(p.body, 32) << "\n";
        }
    }

public:
    SocialMediaSystem() : currentClock_(1000), nextPostId_(1) {}

    void initialize() {
        csv::ensureSampleDatasets(scheduledFile_, publishedFile_);

        DynamicArray<Post> scheduled;
        DynamicArray<Post> published;
        csv::loadPostsCsv(scheduledFile_, scheduled);
        csv::loadPostsCsv(publishedFile_, published);

        int maxId = 0;
        for (int i = 0; i < scheduled.size(); ++i) {
            scheduledQueue_.insert(scheduled[i]);
            if (scheduled[i].id > maxId) {
                maxId = scheduled[i].id;
            }
        }

        long long maxPubTime = 0;
        for (int i = 0; i < published.size(); ++i) {
            publishedFeed_.push_back(published[i]);
            indexPostHashtags(published[i]);
            if (published[i].id > maxId) {
                maxId = published[i].id;
            }
            if (published[i].timestamp > maxPubTime) {
                maxPubTime = published[i].timestamp;
            }
        }

        nextPostId_ = maxId + 1;
        if (maxPubTime >= currentClock_) {
            currentClock_ = maxPubTime + 20;
        }
    }

    void saveAll() const {
        DynamicArray<Post> scheduled = scheduledQueue_.getAllElements();
        bool ok1 = csv::writePostsCsv(scheduledFile_, scheduled);
        bool ok2 = csv::writePostsCsv(publishedFile_, publishedFeed_);
        if (ok1 && ok2) {
            std::cout << "  [OK] Saved " << scheduled.size() << " scheduled posts to '" << scheduledFile_
                      << "' and " << publishedFeed_.size() << " published posts to '" << publishedFile_ << "'.\n";
        } else {
            std::cout << "  [!] Warning: Failed to write one or more CSV files.\n";
        }
    }

    // 1. Compose & Schedule New Post
    void composeAndSchedulePost() {
        std::cout << "\n--- Compose & Schedule New Post ---\n";
        std::string author = readLinePrompt("  Author name: ");
        if (author.empty()) {
            author = "Anonymous";
        }

        std::string body = readLinePrompt("  Post body (include #hashtags): ");
        if (body.empty()) {
            std::cout << "  [!] Post body cannot be empty. Cancelled.\n";
            return;
        }

        DynamicArray<std::string> tags = extractHashtagsFromBody(body);
        std::string extraTagsInput = readLinePrompt("  Extra hashtags (optional, space/comma separated): ");
        if (!extraTagsInput.empty()) {
            DynamicArray<std::string> extra = parseHashtagList(extraTagsInput);
            for (int i = 0; i < extra.size(); ++i) {
                if (!containsTag(tags, extra[i])) {
                    tags.push_back(extra[i]);
                }
            }
        }

        std::cout << "  Current simulated clock is T = " << currentClock_ << ".\n";
        long long ts = readLongLong("  Scheduled timestamp: ");

        Post newPost(nextPostId_++, author, body, tags, 0, ts);
        long long ops = 0;
        scheduledQueue_.insert(newPost, &ops);

        std::cout << "  [OK] Post #" << newPost.id << " scheduled for T=" << newPost.timestamp
                  << " | Extracted tags: " << (tags.empty() ? "none" : ("#" + joinHashtags(tags, " #")))
                  << "\n  [DSA] Min-Heap insert completed in O(log n) (" << ops << " comparisons, heap size = "
                  << scheduledQueue_.size() << ").\n";
    }

    // 2. Edit Unpublished Draft (with Undo / Redo)
    void editUnpublishedDraft() {
        if (scheduledQueue_.isEmpty()) {
            std::cout << "\n  [!] No unpublished drafts in the scheduled queue.\n";
            return;
        }

        DynamicArray<Post> drafts = scheduledQueue_.getAllElements();
        printPostsTable(drafts, "Pending Scheduled Drafts");

        int targetId = readInt("\n  Enter Post ID to edit (0 to cancel): ");
        if (targetId == 0) {
            return;
        }

        Post draft;
        if (!scheduledQueue_.findById(targetId, draft)) {
            std::cout << "  [!] Post ID #" << targetId << " not found in scheduled queue.\n";
            return;
        }

        DraftUndoRedo history;
        bool editing = true;
        while (editing) {
            printPostCard(draft, "Editing Draft #" + std::to_string(draft.id));
            std::cout << "  [Undo stack: " << history.undoCount()
                      << " | Redo stack: " << history.redoCount() << "]\n";
            std::cout << "  1. Edit Body (auto-updates #hashtags)\n";
            std::cout << "  2. Edit Hashtags\n";
            std::cout << "  3. Edit Scheduled Timestamp\n";
            std::cout << "  4. Undo Last Edit  [O(1)]\n";
            std::cout << "  5. Redo Edit       [O(1)]\n";
            std::cout << "  6. Save Changes & Return\n";
            std::cout << "  7. Discard Changes & Return\n";

            int choice = readInt("  Select option: ");
            switch (choice) {
                case 1: {
                    std::string newBody = readLinePrompt("  New body: ");
                    if (newBody.empty()) {
                        std::cout << "  [!] Body cannot be empty.\n";
                        break;
                    }
                    history.recordEdit(draft);
                    draft.body = newBody;
                    DynamicArray<std::string> parsed = extractHashtagsFromBody(newBody);
                    for (int i = 0; i < parsed.size(); ++i) {
                        if (!containsTag(draft.hashtags, parsed[i])) {
                            draft.hashtags.push_back(parsed[i]);
                        }
                    }
                    std::cout << "  [OK] Body updated. Prior snapshot pushed to Undo stack; Redo stack cleared.\n";
                    break;
                }
                case 2: {
                    std::string tagLine = readLinePrompt("  New hashtags (space/comma separated): ");
                    history.recordEdit(draft);
                    draft.hashtags = parseHashtagList(tagLine);
                    std::cout << "  [OK] Hashtags updated. Prior snapshot pushed to Undo stack; Redo stack cleared.\n";
                    break;
                }
                case 3: {
                    long long newTs = readLongLong("  New scheduled timestamp: ");
                    history.recordEdit(draft);
                    draft.timestamp = newTs;
                    std::cout << "  [OK] Timestamp updated. Prior snapshot pushed to Undo stack; Redo stack cleared.\n";
                    break;
                }
                case 4: {
                    if (history.undo(draft)) {
                        std::cout << "  [OK] Undo applied in O(1).\n";
                    } else {
                        std::cout << "  [!] Undo stack underflow: nothing to undo.\n";
                    }
                    break;
                }
                case 5: {
                    if (history.redo(draft)) {
                        std::cout << "  [OK] Redo applied in O(1).\n";
                    } else {
                        std::cout << "  [!] Redo stack underflow: nothing to redo.\n";
                    }
                    break;
                }
                case 6: {
                    scheduledQueue_.updateById(draft);
                    std::cout << "  [OK] Draft #" << draft.id << " saved back to Min-Heap.\n";
                    editing = false;
                    break;
                }
                case 7: {
                    std::cout << "  [OK] Edits discarded.\n";
                    editing = false;
                    break;
                }
                default:
                    std::cout << "  [!] Invalid option.\n";
            }
        }
    }

    // 3. View Next Due Post (O(1) Min-Heap peek)
    void viewNextDuePost() const {
        if (scheduledQueue_.isEmpty()) {
            std::cout << "\n  [!] Scheduled queue is empty. No pending posts.\n";
            return;
        }
        const Post& nextPost = scheduledQueue_.peek();
        printPostCard(nextPost, "Next Due Post (Min-Heap Peek)");
        std::cout << "  [DSA] Min-Heap peek executed in O(1) time.\n";
    }

    // 4. Advance Simulated System Clock & Auto-Publish
    void advanceClockAndPublish() {
        std::cout << "\n--- Advance Simulated System Clock ---\n";
        std::cout << "  Current Clock: T = " << currentClock_ << "\n";
        std::cout << "  1. Advance clock by delta (+ticks)\n";
        std::cout << "  2. Set clock to specific timestamp\n";
        int mode = readInt("  Select option: ");

        if (mode == 1) {
            long long delta = readLongLong("  Enter delta (>= 0): ");
            if (delta < 0) {
                std::cout << "  [!] Cannot move clock backwards.\n";
                return;
            }
            currentClock_ += delta;
        } else if (mode == 2) {
            long long target = readLongLong("  Enter target timestamp: ");
            if (target < currentClock_) {
                std::cout << "  [!] Target timestamp cannot be less than current clock (" << currentClock_ << ").\n";
                return;
            }
            currentClock_ = target;
        } else {
            std::cout << "  [!] Invalid option.\n";
            return;
        }

        std::cout << "  [OK] System clock is now T = " << currentClock_ << ".\n";

        int publishedCount = 0;
        long long heapOps = 0;
        long long mapOps = 0;

        while (!scheduledQueue_.isEmpty() && scheduledQueue_.peek().timestamp <= currentClock_) {
            Post due = scheduledQueue_.extractMin(&heapOps);
            // Assign simulated initial engagement for newly published posts
            due.engagement = 25 + (due.id * 37) % 300;
            publishedFeed_.push_back(due);
            for (int i = 0; i < due.hashtags.size(); ++i) {
                hashtagIndex_.insertOrIncrement(due.hashtags[i], due.id, &mapOps);
            }
            ++publishedCount;
            std::cout << "  -> Auto-Published Post #" << due.id << " (@" << due.author
                      << ", T=" << due.timestamp << ", Engagement=" << due.engagement << ")\n";
        }

        if (publishedCount == 0) {
            std::cout << "  (No posts were due by T = " << currentClock_ << ".)\n";
        } else {
            std::cout << "  [DSA] Extracted " << publishedCount << " posts via Min-Heap O(log n) ("
                      << heapOps << " ops) & indexed hashtags in Hash Map O(1) avg (" << mapOps << " ops).\n";
        }
    }

    // 5. View Published Feed (Sorted via Merge Sort)
    void viewPublishedFeed() const {
        if (publishedFeed_.empty()) {
            std::cout << "\n  [!] Published feed is empty.\n";
            return;
        }

        std::cout << "\n--- View Published Feed (Merge Sort) ---\n";
        std::cout << "  1. Sort by Timestamp (Newest First)\n";
        std::cout << "  2. Sort by Timestamp (Oldest First)\n";
        std::cout << "  3. Sort by Engagement (Highest First)\n";
        int choice = readInt("  Select sort order: ");

        SortCriteria criteria = SortCriteria::TIMESTAMP_DESC;
        std::string label = "Published Feed (Timestamp Desc)";
        if (choice == 2) {
            criteria = SortCriteria::TIMESTAMP_ASC;
            label = "Published Feed (Timestamp Asc)";
        } else if (choice == 3) {
            criteria = SortCriteria::ENGAGEMENT_DESC;
            label = "Published Feed (Engagement Desc)";
        } else if (choice != 1) {
            std::cout << "  [!] Invalid choice, defaulting to Timestamp (Newest First).\n";
        }

        DynamicArray<Post> sorted = publishedFeed_;
        long long comparisons = 0;
        mergeSortPosts(sorted, criteria, &comparisons);
        printPostsTable(sorted, label);
        std::cout << "  [DSA] Custom Merge Sort completed in O(n log n) (" << comparisons << " comparisons).\n";
    }

    // 6. Lookup Posts by Hashtag
    void lookupByHashtag() const {
        std::string query = readLinePrompt("\n  Enter hashtag to search (e.g. #AI or ai): ");
        std::string norm = normalizeHashtag(query);
        if (norm.empty()) {
            std::cout << "  [!] Invalid or empty hashtag.\n";
            return;
        }

        long long probes = 0;
        const HashtagEntry* entry = hashtagIndex_.lookup(norm, &probes);
        if (entry == nullptr) {
            std::cout << "  [!] Hashtag '#" << norm << "' not found in published index. ("
                      << probes << " hash chain probes, O(1) avg)\n";
            return;
        }

        std::cout << "\n  [OK] Hashtag '#" << entry->tag << "' | Frequency: " << entry->frequency
                  << " | Probes: " << probes << " [O(1) avg Hash Map lookup]\n";

        DynamicArray<Post> matches;
        for (int i = 0; i < entry->postIds.size(); ++i) {
            const Post* p = findPublishedById(entry->postIds[i]);
            if (p != nullptr) {
                matches.push_back(*p);
            }
        }
        printPostsTable(matches, "Posts Tagged #" + entry->tag);
    }

    // 7. View Top-K Trending Hashtags
    void viewTopKTrending() const {
        DynamicArray<HashtagEntry> allTags = hashtagIndex_.getAllEntries();
        if (allTags.empty()) {
            std::cout << "\n  [!] No hashtags indexed yet.\n";
            return;
        }

        int k = readInt("\n  Enter K for Top-K trending hashtags: ");
        if (k <= 0) {
            std::cout << "  [!] K must be a positive integer.\n";
            return;
        }

        int m = allTags.size();
        if (k > m) {
            std::cout << "  [i] Requested K=" << k << " exceeds unique tags (m=" << m
                      << "). Showing all " << m << " tags.\n";
            k = m;
        }

        long long ops = 0;
        MaxHeap maxHeap;
        maxHeap.buildHeap(allTags, &ops);

        std::cout << "\n=== Top-" << k << " Trending Hashtags (of " << m << " unique) ===\n";
        std::cout << std::left << std::setw(6) << "Rank" << std::setw(24) << "Hashtag"
                  << std::setw(12) << "Count" << "Post IDs\n";
        std::cout << std::string(64, '-') << "\n";

        for (int rank = 1; rank <= k; ++rank) {
            HashtagEntry top = maxHeap.extractMax(&ops);
            std::ostringstream idsStream;
            for (int j = 0; j < top.postIds.size(); ++j) {
                if (j > 0) idsStream << ", ";
                idsStream << top.postIds[j];
            }
            std::cout << std::left
                      << std::setw(6) << rank
                      << std::setw(24) << ("#" + top.tag)
                      << std::setw(12) << top.frequency
                      << idsStream.str() << "\n";
        }
        std::cout << "  [DSA] Max-Heap build O(m) + " << k << "x extractMax O(K log m) = O(m + K log m) ("
                  << ops << " heap comparisons).\n";
    }

    // 8. Empirical Benchmark & Edge-Case Test Mode
    void runBenchmarkAndEdgeCaseTests() const {
        std::cout << "\n============================================================\n";
        std::cout << "  EMPIRICAL BENCHMARK & EDGE-CASE VERIFICATION SUITE\n";
        std::cout << "============================================================\n";

        int passed = 0;
        int total = 0;

        auto reportTest = [&](const std::string& name, bool ok) {
            ++total;
            if (ok) ++passed;
            std::cout << "  [" << (ok ? "PASS" : "FAIL") << "] " << name << "\n";
        };

        // Edge Case 1: Empty MinHeap peek/extractMin
        {
            MinHeap emptyMin;
            bool threwPeek = false;
            bool threwExtract = false;
            try { emptyMin.peek(); } catch (const std::runtime_error&) { threwPeek = true; }
            try { emptyMin.extractMin(); } catch (const std::runtime_error&) { threwExtract = true; }
            reportTest("Empty Min-Heap peek() & extractMin() underflow handling", threwPeek && threwExtract && emptyMin.isEmpty());
        }

        // Edge Case 2: Empty MaxHeap peek/extractMax
        {
            MaxHeap emptyMax;
            bool threwPeek = false;
            bool threwExtract = false;
            try { emptyMax.peek(); } catch (const std::runtime_error&) { threwPeek = true; }
            try { emptyMax.extractMax(); } catch (const std::runtime_error&) { threwExtract = true; }
            reportTest("Empty Max-Heap peek() & extractMax() underflow handling", threwPeek && threwExtract && emptyMax.isEmpty());
        }

        // Edge Case 3: Undo/Redo Stack Underflow & Redo Clear on New Edit
        {
            DraftUndoRedo ur;
            Post p(1, "Tester", "v1", DynamicArray<std::string>(), 0, 100);
            bool undoEmpty = !ur.undo(p);
            bool redoEmpty = !ur.redo(p);
            ur.recordEdit(p);
            p.body = "v2";
            ur.undo(p);
            bool restoredV1 = (p.body == "v1");
            ur.recordEdit(p);
            p.body = "v3";
            bool redoCleared = !ur.redo(p);
            reportTest("Dual Stack Undo/Redo underflow & Redo-clear on new edit", undoEmpty && redoEmpty && restoredV1 && redoCleared);
        }

        // Edge Case 4: Duplicate hashtags in one post & case-insensitive lookup
        {
            DynamicArray<std::string> parsed = extractHashtagsFromBody("Testing #AI #ai #Ai #DSA #dsa!");
            HashtagHashMap map;
            for (int i = 0; i < parsed.size(); ++i) {
                map.insertOrIncrement(parsed[i], 999);
            }
            const HashtagEntry* e = map.lookup("#Ai");
            reportTest("Duplicate hashtag deduplication & case-insensitive lookup",
                       parsed.size() == 2 && e != nullptr && e->frequency == 1);
        }

        // Edge Case 5: K > unique tags in Top-K
        {
            HashtagHashMap map;
            map.insertOrIncrement("cpp", 1);
            map.insertOrIncrement("dsa", 1);
            map.insertOrIncrement("dsa", 2);
            MaxHeap mh;
            mh.buildHeap(map.getAllEntries());
            int k = 10;
            int extracted = 0;
            while (!mh.isEmpty() && extracted < k) {
                mh.extractMax();
                ++extracted;
            }
            reportTest("Top-K extraction when K > unique tags (m=2, K=10)", extracted == 2);
        }

        std::cout << "  -> Edge-case tests: " << passed << "/" << total << " passed.\n\n";

        // Empirical Scaling Benchmarks
        std::cout << "  Empirical Scaling Benchmark (Time in ms | Operation Counts):\n";
        std::cout << std::left
                  << std::setw(8) << "N"
                  << std::setw(18) << "MinHeap Ins+Ext"
                  << std::setw(18) << "MergeSort O(nlogn)"
                  << std::setw(18) << "HashMap Lookup"
                  << "Top-10 MaxHeap\n";
        std::cout << std::string(78, '-') << "\n";

        const int sizes[3] = {500, 2000, 8000};
        for (int s = 0; s < 3; ++s) {
            int n = sizes[s];
            DynamicArray<Post> dataset(n);
            for (int i = 0; i < n; ++i) {
                long long ts = 10000LL - ((i * 7919LL) % n);
                int eng = (i * 104729) % 10000;
                dataset.push_back(Post(i + 1, "User", "Benchmark #tag", DynamicArray<std::string>(), eng, ts));
            }

            // 1. MinHeap Insert + ExtractMin
            long long heapOps = 0;
            auto t1 = std::chrono::high_resolution_clock::now();
            MinHeap mh;
            for (int i = 0; i < n; ++i) {
                mh.insert(dataset[i], &heapOps);
            }
            for (int i = 0; i < n; ++i) {
                mh.extractMin(&heapOps);
            }
            auto t2 = std::chrono::high_resolution_clock::now();
            double heapMs = std::chrono::duration<double, std::milli>(t2 - t1).count();

            // 2. MergeSort
            DynamicArray<Post> sortCopy = dataset;
            long long sortOps = 0;
            auto t3 = std::chrono::high_resolution_clock::now();
            mergeSortPosts(sortCopy, SortCriteria::ENGAGEMENT_DESC, &sortOps);
            auto t4 = std::chrono::high_resolution_clock::now();
            double sortMs = std::chrono::duration<double, std::milli>(t4 - t3).count();

            // 3. HashMap Lookup
            HashtagHashMap hmap;
            for (int i = 0; i < n; ++i) {
                hmap.insertOrIncrement("tag_" + std::to_string(i), i + 1);
            }
            long long mapOps = 0;
            auto t5 = std::chrono::high_resolution_clock::now();
            for (int i = 0; i < n; ++i) {
                hmap.lookup("tag_" + std::to_string(i), &mapOps);
            }
            auto t6 = std::chrono::high_resolution_clock::now();
            double mapMs = std::chrono::duration<double, std::milli>(t6 - t5).count();

            // 4. MaxHeap Top-10
            DynamicArray<HashtagEntry> entries = hmap.getAllEntries();
            long long topKOps = 0;
            auto t7 = std::chrono::high_resolution_clock::now();
            MaxHeap topHeap;
            topHeap.buildHeap(entries, &topKOps);
            for (int k = 0; k < 10 && !topHeap.isEmpty(); ++k) {
                topHeap.extractMax(&topKOps);
            }
            auto t8 = std::chrono::high_resolution_clock::now();
            double topKMs = std::chrono::duration<double, std::milli>(t8 - t7).count();

            std::ostringstream c1, c2, c3, c4;
            c1 << std::fixed << std::setprecision(2) << heapMs << "ms/" << heapOps;
            c2 << std::fixed << std::setprecision(2) << sortMs << "ms/" << sortOps;
            c3 << std::fixed << std::setprecision(2) << mapMs << "ms/" << mapOps;
            c4 << std::fixed << std::setprecision(2) << topKMs << "ms/" << topKOps;

            std::cout << std::left
                      << std::setw(8) << n
                      << std::setw(18) << c1.str()
                      << std::setw(18) << c2.str()
                      << std::setw(18) << c3.str()
                      << c4.str() << "\n";
        }
        std::cout << "============================================================\n";
    }

    void runInteractive() {
        bool running = true;
        while (running) {
            std::cout << "\n============================================================\n";
            std::cout << "   SOCIAL MEDIA MANAGEMENT SYSTEM (DSA - C++17)\n";
            std::cout << "   Clock: T=" << currentClock_
                      << " | Scheduled: " << scheduledQueue_.size()
                      << " | Published: " << publishedFeed_.size()
                      << " | Unique Tags: " << hashtagIndex_.size() << "\n";
            std::cout << "============================================================\n";
            std::cout << "  1. Compose & Schedule New Post          [Min-Heap O(log n)]\n";
            std::cout << "  2. Edit Unpublished Draft (Undo / Redo) [Stacks O(1)]\n";
            std::cout << "  3. View Next Due Post                   [Min-Heap Peek O(1)]\n";
            std::cout << "  4. Advance Clock & Auto-Publish         [ExtractMin + HashMap]\n";
            std::cout << "  5. View Published Feed                  [Merge Sort O(n log n)]\n";
            std::cout << "  6. Lookup Posts by Hashtag              [Hash Map O(1) avg]\n";
            std::cout << "  7. View Top-K Trending Hashtags         [Max-Heap O(m + K log m)]\n";
            std::cout << "  8. Run Empirical Benchmark & Edge Tests\n";
            std::cout << "  9. Save & Exit\n";
            std::cout << "------------------------------------------------------------\n";

            int choice = readInt("  Enter choice (1-9): ");
            switch (choice) {
                case 1: composeAndSchedulePost(); break;
                case 2: editUnpublishedDraft(); break;
                case 3: viewNextDuePost(); break;
                case 4: advanceClockAndPublish(); break;
                case 5: viewPublishedFeed(); break;
                case 6: lookupByHashtag(); break;
                case 7: viewTopKTrending(); break;
                case 8: runBenchmarkAndEdgeCaseTests(); break;
                case 9:
                    saveAll();
                    std::cout << "  Goodbye!\n";
                    running = false;
                    break;
                default:
                    std::cout << "  [!] Invalid choice. Please enter a number from 1 to 9.\n";
            }
        }
    }
};

int main(int argc, char* argv[]) {
    SocialMediaSystem app;
    app.initialize();

    if (argc > 1 && std::string(argv[1]) == "--test") {
        app.runBenchmarkAndEdgeCaseTests();
        app.saveAll();
        return 0;
    }

    app.runInteractive();
    return 0;
}
