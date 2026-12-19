/**
 * Problem: LeetCode 1961 - Check If String Is a Prefix of Array
 * Difficulty: Easy
 * Language: JavaScript
 * Author: CodeByTushu
 */
/**
 * @param {string} s
 * @param {string[]} words
 * @return {boolean}
 */
var isPrefixString = function(s, words) {
    let built = "";

    for (const word of words) {
        built += word;

        if (built.length > s.length) return false;
        if (built.length === s.length) return built === s;
    }

    return false;
};
