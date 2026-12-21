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

using namespace std;

class SocialMediaSystem {
private:
    MinHeap scheduledQueue_;
    DynamicArray<Post> publishedFeed_;
    HashtagHashMap hashtagIndex_;
    long long currentClock_;
    int nextPostId_;

    const string scheduledFile_ = "scheduled_posts.csv";
    const string publishedFile_ = "published_posts.csv";

    static void clearInputStream() {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    static int readInt(const string& prompt) {
        int val;
        while (true) {
            cout << prompt;
            if (cin >> val) {
                clearInputStream();
                return val;
            }
            cout << "  [!] Invalid integer input. Please try again.\n";
            clearInputStream();
        }
    }

    static long long readLongLong(const string& prompt) {
        long long val;
        while (true) {
            cout << prompt;
            if (cin >> val) {
                clearInputStream();
                return val;
            }
            cout << "  [!] Invalid numeric input. Please try again.\n";
            clearInputStream();
        }
    }

    static string readLinePrompt(const string& prompt) {
        cout << prompt;
        string line;
        getline(cin, line);
        return trimStr(line);
    }

    static string truncateText(const string& s, size_t maxLen) {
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

    void printPostCard(const Post& p, const string& label) const {
        cout << "\n  --- " << label << " ---\n";
        cout << "  ID        : " << p.id << "\n";
        cout << "  Author    : " << p.author << "\n";
        cout << "  Timestamp : " << p.timestamp << "\n";
        cout << "  Engagement: " << p.engagement << "\n";
        cout << "  Hashtags  : " << (p.hashtags.empty() ? "(none)" : joinHashtags(p.hashtags, ", #")) << "\n";
        cout << "  Body      : " << p.body << "\n";
    }

    void printPostsTable(const DynamicArray<Post>& posts, const string& title) const {
        cout << "\n=== " << title << " (" << posts.size() << " posts) ===\n";
        if (posts.empty()) {
            cout << "  (No posts to display.)\n";
            return;
        }

        cout << left
                  << setw(6) << "ID"
                  << setw(14) << "Author"
                  << setw(10) << "Time"
                  << setw(12) << "Engage"
                  << setw(24) << "Hashtags"
                  << "Body\n";
        cout << string(96, '-') << "\n";

        for (int i = 0; i < posts.size(); ++i) {
            const Post& p = posts[i];
            string tagsStr = p.hashtags.empty() ? "-" : ("#" + joinHashtags(p.hashtags, " #"));
            cout << left
                      << setw(6) << p.id
                      << setw(14) << truncateText(p.author, 12)
                      << setw(10) << p.timestamp
                      << setw(12) << p.engagement
                      << setw(24) << truncateText(tagsStr, 22)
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
            cout << "  [OK] Saved " << scheduled.size() << " scheduled posts to '" << scheduledFile_
                      << "' and " << publishedFeed_.size() << " published posts to '" << publishedFile_ << "'.\n";
        } else {
            cout << "  [!] Warning: Failed to write one or more CSV files.\n";
        }
    }

    // 1. Compose & Schedule New Post
    void composeAndSchedulePost() {
        cout << "\n--- Compose & Schedule New Post ---\n";
        string author = readLinePrompt("  Author name: ");
        if (author.empty()) {
            author = "Anonymous";
        }

        string body = readLinePrompt("  Post body (include #hashtags): ");
        if (body.empty()) {
            cout << "  [!] Post body cannot be empty. Cancelled.\n";
            return;
        }

        DynamicArray<string> tags = extractHashtagsFromBody(body);
        string extraTagsInput = readLinePrompt("  Extra hashtags (optional, space/comma separated): ");
        if (!extraTagsInput.empty()) {
            DynamicArray<string> extra = parseHashtagList(extraTagsInput);
            for (int i = 0; i < extra.size(); ++i) {
                if (!containsTag(tags, extra[i])) {
                    tags.push_back(extra[i]);
                }
            }
        }

        cout << "  Current simulated clock is T = " << currentClock_ << ".\n";
        long long ts = readLongLong("  Scheduled timestamp: ");

        Post newPost(nextPostId_++, author, body, tags, 0, ts);
        long long ops = 0;
        scheduledQueue_.insert(newPost, &ops);

        cout << "  [OK] Post #" << newPost.id << " scheduled for T=" << newPost.timestamp
                  << " | Extracted tags: " << (tags.empty() ? "none" : ("#" + joinHashtags(tags, " #")))
                  << "\n  [DSA] Min-Heap insert completed in O(log n) (" << ops << " comparisons, heap size = "
                  << scheduledQueue_.size() << ").\n";
    }

    // 2. Edit Unpublished Draft (with Undo / Redo)
    void editUnpublishedDraft() {
        if (scheduledQueue_.isEmpty()) {
            cout << "\n  [!] No unpublished drafts in the scheduled queue.\n";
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
            cout << "  [!] Post ID #" << targetId << " not found in scheduled queue.\n";
            return;
        }

        DraftUndoRedo history;
        bool editing = true;
        while (editing) {
            printPostCard(draft, "Editing Draft #" + to_string(draft.id));
            cout << "  [Undo stack: " << history.undoCount()
                      << " | Redo stack: " << history.redoCount() << "]\n";
            cout << "  1. Edit Body (auto-updates #hashtags)\n";
            cout << "  2. Edit Hashtags\n";
            cout << "  3. Edit Scheduled Timestamp\n";
            cout << "  4. Undo Last Edit  [O(1)]\n";
            cout << "  5. Redo Edit       [O(1)]\n";
            cout << "  6. Save Changes & Return\n";
            cout << "  7. Discard Changes & Return\n";

            int choice = readInt("  Select option: ");
            switch (choice) {
                case 1: {
                    string newBody = readLinePrompt("  New body: ");
                    if (newBody.empty()) {
                        cout << "  [!] Body cannot be empty.\n";
                        break;
                    }
                    history.recordEdit(draft);
                    draft.body = newBody;
                    DynamicArray<string> parsed = extractHashtagsFromBody(newBody);
                    for (int i = 0; i < parsed.size(); ++i) {
                        if (!containsTag(draft.hashtags, parsed[i])) {
                            draft.hashtags.push_back(parsed[i]);
                        }
                    }
                    cout << "  [OK] Body updated. Prior snapshot pushed to Undo stack; Redo stack cleared.\n";
                    break;
                }
                case 2: {
                    string tagLine = readLinePrompt("  New hashtags (space/comma separated): ");
                    history.recordEdit(draft);
                    draft.hashtags = parseHashtagList(tagLine);
                    cout << "  [OK] Hashtags updated. Prior snapshot pushed to Undo stack; Redo stack cleared.\n";
                    break;
                }
                case 3: {
                    long long newTs = readLongLong("  New scheduled timestamp: ");
                    history.recordEdit(draft);
                    draft.timestamp = newTs;
                    cout << "  [OK] Timestamp updated. Prior snapshot pushed to Undo stack; Redo stack cleared.\n";
                    break;
                }
                case 4: {
                    if (history.undo(draft)) {
                        cout << "  [OK] Undo applied in O(1).\n";
                    } else {
                        cout << "  [!] Undo stack underflow: nothing to undo.\n";
                    }
                    break;
                }
                case 5: {
                    if (history.redo(draft)) {
                        cout << "  [OK] Redo applied in O(1).\n";
                    } else {
                        cout << "  [!] Redo stack underflow: nothing to redo.\n";
                    }
                    break;
                }
                case 6: {
                    scheduledQueue_.updateById(draft);
                    cout << "  [OK] Draft #" << draft.id << " saved back to Min-Heap.\n";
                    editing = false;
                    break;
                }
                case 7: {
                    cout << "  [OK] Edits discarded.\n";
                    editing = false;
                    break;
                }
                default:
                    cout << "  [!] Invalid option.\n";
            }
        }
    }

    // 3. View Next Due Post (O(1) Min-Heap peek)
    void viewNextDuePost() const {
        if (scheduledQueue_.isEmpty()) {
            cout << "\n  [!] Scheduled queue is empty. No pending posts.\n";
            return;
        }
        const Post& nextPost = scheduledQueue_.peek();
        printPostCard(nextPost, "Next Due Post (Min-Heap Peek)");
        cout << "  [DSA] Min-Heap peek executed in O(1) time.\n";
    }

    // 4. Advance Simulated System Clock & Auto-Publish
    void advanceClockAndPublish() {
        cout << "\n--- Advance Simulated System Clock ---\n";
        cout << "  Current Clock: T = " << currentClock_ << "\n";
        cout << "  1. Advance clock by delta (+ticks)\n";
        cout << "  2. Set clock to specific timestamp\n";
        int mode = readInt("  Select option: ");

        if (mode == 1) {
            long long delta = readLongLong("  Enter delta (>= 0): ");
            if (delta < 0) {
                cout << "  [!] Cannot move clock backwards.\n";
                return;
            }
            currentClock_ += delta;
        } else if (mode == 2) {
            long long target = readLongLong("  Enter target timestamp: ");
            if (target < currentClock_) {
                cout << "  [!] Target timestamp cannot be less than current clock (" << currentClock_ << ").\n";
                return;
            }
            currentClock_ = target;
        } else {
            cout << "  [!] Invalid option.\n";
            return;
        }

        cout << "  [OK] System clock is now T = " << currentClock_ << ".\n";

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
            cout << "  -> Auto-Published Post #" << due.id << " (@" << due.author
                      << ", T=" << due.timestamp << ", Engagement=" << due.engagement << ")\n";
        }

        if (publishedCount == 0) {
            cout << "  (No posts were due by T = " << currentClock_ << ".)\n";
        } else {
            cout << "  [DSA] Extracted " << publishedCount << " posts via Min-Heap O(log n) ("
                      << heapOps << " ops) & indexed hashtags in Hash Map O(1) avg (" << mapOps << " ops).\n";
        }
    }

    // 5. View Published Feed (Sorted via Merge Sort)
    void viewPublishedFeed() const {
        if (publishedFeed_.empty()) {
            cout << "\n  [!] Published feed is empty.\n";
            return;
        }

        cout << "\n--- View Published Feed (Merge Sort) ---\n";
        cout << "  1. Sort by Timestamp (Newest First)\n";
        cout << "  2. Sort by Timestamp (Oldest First)\n";
        cout << "  3. Sort by Engagement (Highest First)\n";
        int choice = readInt("  Select sort order: ");

        SortCriteria criteria = SortCriteria::TIMESTAMP_DESC;
        string label = "Published Feed (Timestamp Desc)";
        if (choice == 2) {
            criteria = SortCriteria::TIMESTAMP_ASC;
            label = "Published Feed (Timestamp Asc)";
        } else if (choice == 3) {
            criteria = SortCriteria::ENGAGEMENT_DESC;
            label = "Published Feed (Engagement Desc)";
        } else if (choice != 1) {
            cout << "  [!] Invalid choice, defaulting to Timestamp (Newest First).\n";
        }

        DynamicArray<Post> sorted = publishedFeed_;
        long long comparisons = 0;
        mergeSortPosts(sorted, criteria, &comparisons);
        printPostsTable(sorted, label);
        cout << "  [DSA] Custom Merge Sort completed in O(n log n) (" << comparisons << " comparisons).\n";
    }

    // 6. Lookup Posts by Hashtag
    void lookupByHashtag() const {
        string query = readLinePrompt("\n  Enter hashtag to search (e.g. #AI or ai): ");
        string norm = normalizeHashtag(query);
        if (norm.empty()) {
            cout << "  [!] Invalid or empty hashtag.\n";
            return;
        }

        long long probes = 0;
        const HashtagEntry* entry = hashtagIndex_.lookup(norm, &probes);
        if (entry == nullptr) {
            cout << "  [!] Hashtag '#" << norm << "' not found in published index. ("
                      << probes << " hash chain probes, O(1) avg)\n";
            return;
        }

        cout << "\n  [OK] Hashtag '#" << entry->tag << "' | Frequency: " << entry->frequency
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
            cout << "\n  [!] No hashtags indexed yet.\n";
            return;
        }

        int k = readInt("\n  Enter K for Top-K trending hashtags: ");
        if (k <= 0) {
            cout << "  [!] K must be a positive integer.\n";
            return;
        }

        int m = allTags.size();
        if (k > m) {
            cout << "  [i] Requested K=" << k << " exceeds unique tags (m=" << m
                      << "). Showing all " << m << " tags.\n";
            k = m;
        }

        long long ops = 0;
        MaxHeap maxHeap;
        maxHeap.buildHeap(allTags, &ops);

        cout << "\n=== Top-" << k << " Trending Hashtags (of " << m << " unique) ===\n";
        cout << left << setw(6) << "Rank" << setw(24) << "Hashtag"
                  << setw(12) << "Count" << "Post IDs\n";
        cout << string(64, '-') << "\n";

        for (int rank = 1; rank <= k; ++rank) {
            HashtagEntry top = maxHeap.extractMax(&ops);
            ostringstream idsStream;
            for (int j = 0; j < top.postIds.size(); ++j) {
                if (j > 0) idsStream << ", ";
                idsStream << top.postIds[j];
            }
            cout << left
                      << setw(6) << rank
                      << setw(24) << ("#" + top.tag)
                      << setw(12) << top.frequency
                      << idsStream.str() << "\n";
        }
        cout << "  [DSA] Max-Heap build O(m) + " << k << "x extractMax O(K log m) = O(m + K log m) ("
                  << ops << " heap comparisons).\n";
    }

    // 8. Empirical Benchmark & Edge-Case Test Mode
    void runBenchmarkAndEdgeCaseTests() const {
        cout << "\n============================================================\n";
        cout << "  EMPIRICAL BENCHMARK & EDGE-CASE VERIFICATION SUITE\n";
        cout << "============================================================\n";

        int passed = 0;
        int total = 0;

        auto reportTest = [&](const string& name, bool ok) {
            ++total;
            if (ok) ++passed;
            cout << "  [" << (ok ? "PASS" : "FAIL") << "] " << name << "\n";
        };

        // Edge Case 1: Empty MinHeap peek/extractMin
        {
            MinHeap emptyMin;
            bool threwPeek = false;
            bool threwExtract = false;
            try { emptyMin.peek(); } catch (const runtime_error&) { threwPeek = true; }
            try { emptyMin.extractMin(); } catch (const runtime_error&) { threwExtract = true; }
            reportTest("Empty Min-Heap peek() & extractMin() underflow handling", threwPeek && threwExtract && emptyMin.isEmpty());
        }

        // Edge Case 2: Empty MaxHeap peek/extractMax
        {
            MaxHeap emptyMax;
            bool threwPeek = false;
            bool threwExtract = false;
            try { emptyMax.peek(); } catch (const runtime_error&) { threwPeek = true; }
            try { emptyMax.extractMax(); } catch (const runtime_error&) { threwExtract = true; }
            reportTest("Empty Max-Heap peek() & extractMax() underflow handling", threwPeek && threwExtract && emptyMax.isEmpty());
        }

        // Edge Case 3: Undo/Redo Stack Underflow & Redo Clear on New Edit
        {
            DraftUndoRedo ur;
            Post p(1, "Tester", "v1", DynamicArray<string>(), 0, 100);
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
            DynamicArray<string> parsed = extractHashtagsFromBody("Testing #AI #ai #Ai #DSA #dsa!");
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

        cout << "  -> Edge-case tests: " << passed << "/" << total << " passed.\n\n";

        // Empirical Scaling Benchmarks
        cout << "  Empirical Scaling Benchmark (Time in ms | Operation Counts):\n";
        cout << left
                  << setw(8) << "N"
                  << setw(18) << "MinHeap Ins+Ext"
                  << setw(18) << "MergeSort O(nlogn)"
                  << setw(18) << "HashMap Lookup"
                  << "Top-10 MaxHeap\n";
        cout << string(78, '-') << "\n";

        const int sizes[3] = {500, 2000, 8000};
        for (int s = 0; s < 3; ++s) {
            int n = sizes[s];
            DynamicArray<Post> dataset(n);
            for (int i = 0; i < n; ++i) {
                long long ts = 10000LL - ((i * 7919LL) % n);
                int eng = (i * 104729) % 10000;
                dataset.push_back(Post(i + 1, "User", "Benchmark #tag", DynamicArray<string>(), eng, ts));
            }

            // 1. MinHeap Insert + ExtractMin
            long long heapOps = 0;
            auto t1 = chrono::high_resolution_clock::now();
            MinHeap mh;
            for (int i = 0; i < n; ++i) {
                mh.insert(dataset[i], &heapOps);
            }
            for (int i = 0; i < n; ++i) {
                mh.extractMin(&heapOps);
            }
            auto t2 = chrono::high_resolution_clock::now();
            double heapMs = chrono::duration<double, milli>(t2 - t1).count();

            // 2. MergeSort
            DynamicArray<Post> sortCopy = dataset;
            long long sortOps = 0;
            auto t3 = chrono::high_resolution_clock::now();
            mergeSortPosts(sortCopy, SortCriteria::ENGAGEMENT_DESC, &sortOps);
            auto t4 = chrono::high_resolution_clock::now();
            double sortMs = chrono::duration<double, milli>(t4 - t3).count();

            // 3. HashMap Lookup
            HashtagHashMap hmap;
            for (int i = 0; i < n; ++i) {
                hmap.insertOrIncrement("tag_" + to_string(i), i + 1);
            }
            long long mapOps = 0;
            auto t5 = chrono::high_resolution_clock::now();
            for (int i = 0; i < n; ++i) {
                hmap.lookup("tag_" + to_string(i), &mapOps);
            }
            auto t6 = chrono::high_resolution_clock::now();
            double mapMs = chrono::duration<double, milli>(t6 - t5).count();

            // 4. MaxHeap Top-10
            DynamicArray<HashtagEntry> entries = hmap.getAllEntries();
            long long topKOps = 0;
            auto t7 = chrono::high_resolution_clock::now();
            MaxHeap topHeap;
            topHeap.buildHeap(entries, &topKOps);
            for (int k = 0; k < 10 && !topHeap.isEmpty(); ++k) {
                topHeap.extractMax(&topKOps);
            }
            auto t8 = chrono::high_resolution_clock::now();
            double topKMs = chrono::duration<double, milli>(t8 - t7).count();

            ostringstream c1, c2, c3, c4;
            c1 << fixed << setprecision(2) << heapMs << "ms/" << heapOps;
            c2 << fixed << setprecision(2) << sortMs << "ms/" << sortOps;
            c3 << fixed << setprecision(2) << mapMs << "ms/" << mapOps;
            c4 << fixed << setprecision(2) << topKMs << "ms/" << topKOps;

            cout << left
                      << setw(8) << n
                      << setw(18) << c1.str()
                      << setw(18) << c2.str()
                      << setw(18) << c3.str()
                      << c4.str() << "\n";
        }
        cout << "============================================================\n";
    }

    void runInteractive() {
        bool running = true;
        while (running) {
            cout << "\n============================================================\n";
            cout << "   SOCIAL MEDIA MANAGEMENT SYSTEM (DSA - C++17)\n";
            cout << "   Clock: T=" << currentClock_
                      << " | Scheduled: " << scheduledQueue_.size()
                      << " | Published: " << publishedFeed_.size()
                      << " | Unique Tags: " << hashtagIndex_.size() << "\n";
            cout << "============================================================\n";
            cout << "  1. Compose & Schedule New Post          [Min-Heap O(log n)]\n";
            cout << "  2. Edit Unpublished Draft (Undo / Redo) [Stacks O(1)]\n";
            cout << "  3. View Next Due Post                   [Min-Heap Peek O(1)]\n";
            cout << "  4. Advance Clock & Auto-Publish         [ExtractMin + HashMap]\n";
            cout << "  5. View Published Feed                  [Merge Sort O(n log n)]\n";
            cout << "  6. Lookup Posts by Hashtag              [Hash Map O(1) avg]\n";
            cout << "  7. View Top-K Trending Hashtags         [Max-Heap O(m + K log m)]\n";
            cout << "  8. Run Empirical Benchmark & Edge Tests\n";
            cout << "  9. Save & Exit\n";
            cout << "------------------------------------------------------------\n";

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
                    cout << "  Goodbye!\n";
                    running = false;
                    break;
                default:
                    cout << "  [!] Invalid choice. Please enter a number from 1 to 9.\n";
            }
        }
    }
};

int main(int argc, char* argv[]) {
    SocialMediaSystem app;
    app.initialize();

    if (argc > 1 && string(argv[1]) == "--test") {
        app.runBenchmarkAndEdgeCaseTests();
        app.saveAll();
        return 0;
    }

    app.runInteractive();
    return 0;
}
