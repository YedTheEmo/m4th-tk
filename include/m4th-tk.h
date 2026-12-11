/*
m4th-tk is just a one header file "sample-ish" implementation
of Discrete Math Algorithms.

As such, the implementation will take plenty of liberty in how robust and
architecturally sound the implementation details will be, completely
disregarding the possible best coding practices and architectural design.

Unicode mathematical notations are included in the source code for reference.
These were generated via the following website: <https://www.unicodeit.net/>

Feel free to copy sections of code from this file and adapt for your use case.

No AI was used in the writing of absolutely anything in this repository.

Doggy:

⠀⠀⠀⠀⠀⣀⣠⣤⣤⣤⣤⣄⣀⠀⠀⠀⠀⠀
⠀⠀⢀⣴⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣦⡀⠀⠀
⠀⣴⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⠟⢿⣿⣷⡀⠀
⣸⣿⣿⣿⣿⣿⣿⣿⣿⣿⠟⠁⠀⣴⢿⣿⣧⠀
⣿⣿⣿⣿⣿⡿⠛⣩⠍⠀⠀⠀⠐⠉⢠⣿⣿⡇
⣿⡿⠛⠋⠉⠀⠀⠀⠀⠀⠀⠀⠀⢠⣿⣿⣿⣿
⢹⣿⣤⠄⠀⠀⠀⠀⠀⠀⠀⠀⢠⣿⣿⣿⣿⡏
⠀⠻⡏⠀⠀⠀⠀⠀⠀⠀⠀⠀⢿⣿⣿⣿⠟⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢻⠟⠁⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀

-yedhriel
*/

#ifndef M4TH_TK_H
#define M4TH_TK_H
#include <array>
#include <concepts>
#include <vector>

namespace m4th {
//===------------------------------------------------------===
//
//  Anything starting from here to the next comment block header
//  are stateless free functions
//
//===------------------------------------------------------===

/// Factorize by Trial Division
template <std::integral Integral>
inline std::vector<Integral> factorizeTrial(Integral Number) {
  std::vector<Integral> Factors;
  while (Number % 2 == 0) {
    Factors.push_back(2);
    Number /= 2;
  }
  for (Integral I = 3; I <= Number / I; I += 2) {
    while (Number % I == 0) {
      Factors.push_back(I);
      Number /= I;
    }
  }
  if (Number > 1)
    Factors.push_back(Number);
  return Factors;
}

/// Alias for preferred facotrization algorithm: Trial Division
template <std::integral Integral>
inline std::vector<Integral> factorize(Integral Number) {
  return factorizeTrial(Number);
}

/// Find the first true value in a montonic sequence
///
/// Uses Binary Search and takes a custom Predicate Function to find x*
///
/// x* = min { x ∈ I | P(x) = 1 }
template <std::integral Integral, typename Predicate>
inline Integral firstTrue(Integral Lo, Integral Hi, Predicate ThePredicate) {
  while (Lo < Hi) {
    const Integral Mid = Lo + (Hi - Lo) / 2;
    if (ThePredicate(Mid)) {
      Hi = Mid;
    } else {
      Lo = Mid + 1;
    }
  }
  return Lo;
}

//===------------------------------------------------------===
//
//  Anything Starting here to the next comment block header
//  are stateful constructs
//
//===------------------------------------------------------===

/// Prefix Sum stateful construct
///
/// Given Array:
///
/// A = (a₀, a₁, ..., a_(N-1)) ∈ Gᴺ
///
/// Prefix Sum Array Construction is:
///
/// P₀ = 0
///
/// Pₖ = ∑_(i=0 to k-1) aᵢ = P_(k-1) + a_(k-1),   ∀ k ∈ {1, 2, ..., N}
///
/// Range Sum Query
///
/// S(L, R) = ∑_(i=0 to R) aᵢ - ∑_(i=0 to L-1) aᵢ = P_(R+1) - P_L
template <std::integral Integral> class PrefixSum {
private:
  std::vector<Integral> PrefixArray;

public:
  PrefixSum() = default;

  explicit PrefixSum(const std::vector<Integral> &Array) {
    const std::size_t Size = Array.size();
    this->PrefixArray.resize(Size + 1, 0);
    for (std::size_t I = 0; I < Size; ++I) {
      this->PrefixArray[I + 1] = this->PrefixArray[I] + Array[I];
    }
  }

  Integral queryPrefix(std::size_t Idx) const { return this->PrefixArray[Idx]; }

  Integral queryRange(std::size_t Lo, std::size_t Hi) const {
    return this->PrefixArray[Hi + 1] - this->PrefixArray[Lo];
  }
};

/// FenwickTree (Binary Indexed Tree) stateful construct
///
/// Array:
///   A = (a₁, a₂, ..., a_N) ∈ Gᴺ
///
/// Node partial sum definition over dyadic range:
///   Tₖ = ∑_(i = k - lsb(k) + 1 to k) aᵢ = Pₖ - P_(k - lsb(k))
///
/// Prefix Query
///   Pₖ = Tₖ + P_(k - lsb(k))
///
/// Point Update:
///   j_(m+1) = j_m + lsb(j_m),   with j₀ = k
template <std::integral Integral> class FenwickTree {
private:
  std::vector<Integral> Tree;

private:
  static constexpr std::size_t lsbImpl(std::size_t K) { return K & (~K + 1); }

public:
  explicit FenwickTree(const std::vector<Integral> &BaseArray)
      : Tree(BaseArray.size() + 1, 0) {
    // Generate the sequence T
    // Tₖ = ∑_(i = k - lsb(k) + 1 to k) aᵢ = Pₖ - P_(k - lsb(k))
    for (std::size_t K = 1; K < Tree.size(); ++K) {
      std::size_t I = K - lsbImpl(K) + 1;
      while (I <= K) {
        this->Tree[K] += BaseArray[I - 1]; // I'm so confused but it works...
        ++I;
      }
    }
  }

  // TODO: Convert the following logic to interation
  Integral prefixQuery(std::size_t Idx) {
    // Idx is k
    if (Idx == 0)
      return Integral{};
    return Tree[Idx] + prefixQuery(Idx - lsbImpl(Idx));
  }

  void pointUpdate(std::size_t Idx, Integral Delta) {
    // j_(m+1) = j_m + lsb(j_m),   with j₀ = k
    while (Idx < Tree.size()) {
      Tree[Idx] += Delta;
      Idx += lsbImpl(Idx);
    }
  }

  Integral rangeQuery(std::size_t Left, std::size_t Right) {
    return prefixQuery(Right) - prefixQuery(Left - 1);
  }
};

/// Segment Tree stateful construct
template <std::integral Integral> class SegmentTree {
private:
  // We store the tree as a flat array and use tricky arithmetic to emulate tree
  // traversals, e.g., i, i * 2, i * 2 + 1, i / 2
  std::size_t Size;
  std::vector<Integral> Tree;

private:
  static constexpr std::size_t getLeftIndex(std::size_t Idx) { return 2 * Idx; }

  static constexpr std::size_t getRightIndex(std::size_t Idx) {
    return 2 * Idx + 1;
  }

  static constexpr std::size_t getParentIndex(std::size_t Idx) {
    return Idx / 2;
  }

  static constexpr std::size_t getMidpoint(std::size_t L, std::size_t R) {
    return L + (R - L) / 2;
  }

  void generateTreeImpl(std::size_t Idx, std::size_t L, std::size_t R,
                        const std::vector<Integral> &BaseArray) {
    // Base Case
    if (L == R) {
      // Leaf node
      Tree[Idx] = BaseArray[L - 1];
      return;
    }
    // v_[l, r] = v_[l, m] + v_[m+1, r]
    const std::size_t Mid = getMidpoint(L, R);
    generateTreeImpl(getLeftIndex(Idx), L, Mid, BaseArray);
    generateTreeImpl(getRightIndex(Idx), Mid + 1, R, BaseArray);
    Tree[Idx] = Tree[getLeftIndex(Idx)] + Tree[getRightIndex(Idx)];
  }

  void pointUpdateImpl(std::size_t Idx, std::size_t L, std::size_t R,
                       std::size_t TargetIdx, Integral NewValue) {
    if (L == R) {
      Tree[Idx] = NewValue;
      return;
    }
    const std::size_t Mid = getMidpoint(L, R);
    if (TargetIdx <= Mid) {
      pointUpdateImpl(getLeftIndex(Idx), L, Mid, TargetIdx, NewValue);
    } else {
      pointUpdateImpl(getRightIndex(Idx), Mid + 1, R, TargetIdx, NewValue);
    }
    Tree[Idx] = Tree[getLeftIndex(Idx)] + Tree[getRightIndex(Idx)];
  }

  Integral rangeQueryImpl(std::size_t Idx, std::size_t L, std::size_t R,
                          std::size_t QL, std::size_t QR) const {
    if (QL <= L && R <= QR) {
      return Tree[Idx];
    }
    if (QR < L || QL > R) {
      return Integral{0};
    }
    const std::size_t Mid = getMidpoint(L, R);
    return rangeQueryImpl(getLeftIndex(Idx), L, Mid, QL, QR) +
           rangeQueryImpl(getRightIndex(Idx), Mid + 1, R, QL, QR);
  }

public:
  explicit SegmentTree(const std::vector<Integral> &BaseArray)
      : Size(BaseArray.size()), Tree(BaseArray.size() * 4, 0) {
    generateTreeImpl(1, 1, this->Size, BaseArray);
  }

  // Base array modfiications at index Idx should update our tree as well
  void pointUpdate(std::size_t Idx, Integral NewValue) {
    if (this->Size == 0 || Idx >= Size)
      return;
    pointUpdateImpl(1, 1, this->Size, Idx + 1, NewValue);
  }

  Integral rangeQuery(std::size_t QL, std::size_t QR) const {
    if (this->Size == 0 || QL > QR || QL >= this->Size)
      return Integral{0};
    const std::size_t ClampedQR = std::min(QR, this->Size - 1);
    return rangeQueryImpl(1, 1, this->Size, QL + 1, ClampedQR + 1);
  }
};

} // namespace m4th

#endif
