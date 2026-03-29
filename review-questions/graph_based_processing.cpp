//
// Created by Ernest on 2/16/2026.
//

#include <atomic>
#include <map>
#include <memory>
#include <set>
#include <vector>

class Task {
public:
    virtual ~Task() = default;
    virtual bool run() = 0;
};

/**
* Abstraction of a Graph based dependency resolution computational framework
*/
class Node final {
public:
    /**
     * Constructs a node, this node is free-standing and disconnected from any graph
     * @param task this is the tasking object.  Object *must* be heap allocated, as this instantiation takes ownership of it
     * @param id the id of the task for quick reference
     */
    Node(Task* task, size_t id) : mTask(task), mId(id) {};
    ~Node() = default;

    [[nodiscard]] size_t getId() const { return mId; }

    void addDependency(const std::shared_ptr<Node>& dependency) {
        mDependencies.insert(dependency);
    }

    void calculate() {
        mTask->run();
        mHasBeenCalculated = true;
    }

    [[nodiscard]] bool finished() const {
        return mHasBeenCalculated;
    }

private:
    std::unique_ptr<Task> mTask;
    size_t mId;
    std::set<std::shared_ptr<Node>> mDependencies;
    std::atomic_bool mHasBeenCalculated{false};
};

class Graph {
public:
    /**
     * Builder Type, allows for convenient construction of a graph type
     */
    class GraphBuilder final {
    public:
        GraphBuilder() = default;
        ~GraphBuilder() = default;
        GraphBuilder& addNode(Task* task, size_t& id) {
            id = mCounter++;
            std::shared_ptr<Node> n = std::make_shared<Node>(task, id);
            mNodes[id] = n;
            return *this;
        }

        GraphBuilder& addDependency(size_t rootId, size_t dependencyId) {
            mNodes[rootId]->addDependency(mNodes[dependencyId]);
            return *this;
        }

        // Implementation not provided, assume that Builder calculates a vector of vectors that orders each stage of parallel tasks that can be run
        // traversal of graph is here
        [[nodiscard]] Graph build() const;
    private:
        std::atomic_uint64_t mCounter{0};
        std::map<size_t, std::shared_ptr<Node>> mNodes;
    };

    // implementation not provided, assume that graph takes mCalculationOrder and parallelizes as best it can with the data structure
    void run();
private:
    std::vector<std::vector<std::shared_ptr<Node>>> mCalculationOrder;
};