/** @file
 * definition of class template RangeT
 */

#ifndef RANGE_T_H
#define RANGE_T_H

/**************************************************************************/

/** provides a class template to select ranges of containers.
 *
 * This class can be used to define a range for a container access.
 * One major application is to extend the applicability of `for` range
 * loops.
 * There are two main purposes:
 * - provide a sub-range of a container
 * - provide a reversed range view of a container.
 *
 * This is comparable to `std::string_view` which may provide a (sub-)range
 * of a `std::string` without copying contents.
 *
 * @tparam ITERATOR the iterator type
 */
template <typename ITERATOR>
struct RangeT {

  // constants:

  /// begin of range
  const ITERATOR first;
  /// end of range
  const ITERATOR last;

  // methods:

  /// @name Construction & Destruction
  ///@{

  /** constructor.
   *
   * @param first begin of range
   * @param last end of range
   */
  constexpr RangeT(ITERATOR first, ITERATOR last):
    first(first), last(last)
  { }

  /** constructor.
   *
   * This can be used only if the iterator @a ITERATOR is of category
   * [random access iterator](https://en.cppreference.com/w/cpp/named_req/RandomAccessIterator)
   * (i.e. ITERATOR + ITERATOR::difference_type must be defined).
   *
   * @param first begin of range
   * @param n size of range
   */
  constexpr RangeT(ITERATOR first, size_t n):
    first(first), last(first + n)
  { }

  ///@}

  /// @name Retrieval
  ///@{

  /** returns begin of range.
   *
   * @return begin of range
   */
  constexpr ITERATOR begin() { return first; }

  /** returns begin of range.
   *
   * @return begin of range
   */
  constexpr ITERATOR begin() const { return first; }

  /** returns end of range.
   *
   * @return end of range
   */
  constexpr ITERATOR end() { return last; }

  /** returns end of range.
   *
   * @return end of range
   */
  constexpr ITERATOR end() const { return last; }

  ///@}
};

/**************************************************************************/

#endif // RANGE_T_H
